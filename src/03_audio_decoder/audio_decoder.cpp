/**
 * ============================================================================
 * 文件: audio_decoder.cpp
 * 功能: 音频解码器类实现
 * ============================================================================
 */

#include "audio_decoder.h"
#include "utils.h"

namespace FFmpegLearning {

AudioDecoder::AudioDecoder()
    : codec_(nullptr)
    , codec_ctx_(nullptr)
    , swr_ctx_(nullptr)
    , target_sample_fmt_(AUDIO_OUTPUT_FORMAT)
    , target_sample_rate_(AUDIO_OUTPUT_SAMPLE_RATE)
{
    // 初始化目标声道布局为立体声
    // av_channel_layout_default: 设置为默认的声道布局
    // 2 表示双声道（立体声）
    av_channel_layout_default(&target_ch_layout_, 2);
}

AudioDecoder::~AudioDecoder() {
    close();
}

bool AudioDecoder::init(const AVCodecParameters* codecpar) {
    if (codecpar == nullptr) {
        LOG_ERROR("编解码器参数为空");
        return false;
    }
    
    // ========================================================================
    // 步骤 1: 查找解码器
    // ========================================================================
    
    // avcodec_find_decoder: 根据编解码器 ID 查找解码器
    // 
    // 参数：codec_id - 编解码器 ID（如 AV_CODEC_ID_AAC、AV_CODEC_ID_MP3）
    // 
    // 返回：
    //   非空: 找到解码器
    //   nullptr: 未找到解码器（可能是 FFmpeg 编译时未启用该编解码器）
    // 
    // 常见音频编解码器：
    //   AV_CODEC_ID_AAC: AAC 音频编码
    //   AV_CODEC_ID_MP3: MP3 音频编码
    //   AV_CODEC_ID_OPUS: Opus 音频编码
    //   AV_CODEC_ID_VORBIS: Vorbis 音频编码
    codec_ = avcodec_find_decoder(codecpar->codec_id);
    if (codec_ == nullptr) {
        LOG_ERROR("未找到解码器: %s", getCodecName(codecpar->codec_id).c_str());
        return false;
    }
    
    LOG_INFO("找到解码器: %s", codec_->long_name);
    
    // ========================================================================
    // 步骤 2: 分配解码器上下文
    // ========================================================================
    
    // avcodec_alloc_context3: 分配并初始化解码器上下文
    // 
    // 参数：codec - 解码器指针
    // 返回：解码器上下文指针
    // 
    // 解码器上下文包含：
    //   - 编解码器配置参数
    //   - 内部状态和缓冲区
    //   - 解码选项
    codec_ctx_ = avcodec_alloc_context3(codec_);
    if (codec_ctx_ == nullptr) {
        LOG_ERROR("分配解码器上下文失败");
        return false;
    }
    
    // ========================================================================
    // 步骤 3: 从 AVCodecParameters 复制参数到解码器上下文
    // ========================================================================
    
    // avcodec_parameters_to_context: 将编解码器参数复制到上下文
    // 
    // 为什么需要这一步？
    // - AVStream 中的 codecpar 只包含参数，不包含解码状态
    // - AVCodecContext 是实际的解码器，需要完整的配置
    // 
    // 复制的参数包括：
    //   - 采样率（sample_rate）
    //   - 声道布局（ch_layout）
    //   - 采样格式（sample_fmt）
    //   - 比特率（bit_rate）
    //   - extradata（额外配置数据，某些编解码器需要）
    int ret = avcodec_parameters_to_context(codec_ctx_, codecpar);
    if (!checkFFmpegError(ret, "复制编解码器参数失败")) {
        close();
        return false;
    }
    
    // ========================================================================
    // 步骤 4: 打开解码器
    // ========================================================================
    
    // avcodec_open2: 打开解码器
    // 
    // 参数：
    //   codec_ctx_: 解码器上下文
    //   codec_: 解码器
    //   nullptr: 选项字典（nullptr 表示使用默认选项）
    // 
    // 功能：
    //   - 初始化解码器内部状态
    //   - 分配内部缓冲区
    //   - 验证参数有效性
    // 
    // 注意：
    //   - 打开后不能再修改 codec_ctx_ 的参数
    //   - 必须在解码前调用
    ret = avcodec_open2(codec_ctx_, codec_, nullptr);
    if (!checkFFmpegError(ret, "打开解码器失败")) {
        close();
        return false;
    }
    
    LOG_INFO("解码器打开成功");
    
    // ========================================================================
    // 步骤 5: 初始化重采样器
    // ========================================================================
    
    if (!initResampler()) {
        close();
        return false;
    }
    
    return true;
}

void AudioDecoder::close() {
    // 按照与初始化相反的顺序释放资源
    safeFree(&swr_ctx_);
    safeFree(&codec_ctx_);
    
    codec_ = nullptr;
}

bool AudioDecoder::decode(AVPacket* packet, AVFrame* frame) {
    if (codec_ctx_ == nullptr || frame == nullptr) {
        return false;
    }
    
    // ========================================================================
    // FFmpeg 新版解码 API（FFmpeg 3.1+）
    // ========================================================================
    // 
    // 新版 API 将解码分为两个步骤：
    // 1. avcodec_send_packet(): 发送压缩数据包给解码器
    // 2. avcodec_receive_frame(): 从解码器接收解码后的帧
    // 
    // 为什么要分两步？
    // - 支持异步解码和硬件加速
    // - 更灵活的缓冲区管理
    // - 一个 packet 可能解码出多个 frame
    // 
    // ========================================================================
    
    // 步骤 1: 发送数据包
    int ret = avcodec_send_packet(codec_ctx_, packet);
    
    // 返回值说明：
    //   0: 成功
    //   AVERROR(EAGAIN): 需要先读取输出帧再发送新数据
    //   AVERROR_EOF: 解码器已经刷新完毕
    //   其他负数: 错误
    
    if (ret < 0 && ret != AVERROR(EAGAIN) && ret != AVERROR_EOF) {
        checkFFmpegError(ret, "发送数据包到解码器失败");
        return false;
    }
    
    // 步骤 2: 接收解码帧
    ret = avcodec_receive_frame(codec_ctx_, frame);
    
    // 返回值说明：
    //   0: 成功接收一帧
    //   AVERROR(EAGAIN): 需要发送更多数据包
    //   AVERROR_EOF: 解码器已经刷新完毕
    //   其他负数: 错误
    
    if (ret == AVERROR(EAGAIN) || ret == AVERROR_EOF) {
        // 正常情况：需要更多数据或已结束
        return false;
    }
    
    if (ret < 0) {
        checkFFmpegError(ret, "从解码器接收帧失败");
        return false;
    }
    
    // 成功解码一帧
    return true;
}

bool AudioDecoder::savePCMToFile(AVFrame* frame, FILE* output_file) {
    if (frame == nullptr || output_file == nullptr || swr_ctx_ == nullptr) {
        return false;
    }
    
    // ========================================================================
    // 重采样（格式转换）
    // ========================================================================
    
    // 计算输出样本数
    // swr_get_out_samples: 计算重采样后的样本数
    // 参数：
    //   swr_ctx_: 重采样上下文
    //   frame->nb_samples: 输入样本数
    int out_samples = swr_get_out_samples(swr_ctx_, frame->nb_samples);
    
    // 计算输出缓冲区大小
    // av_samples_get_buffer_size: 计算音频缓冲区大小
    // 参数：
    //   nullptr: linesize（每个平面的字节数，不需要时传 nullptr）
    //   target_ch_layout_.nb_channels: 声道数
    //   out_samples: 样本数
    //   target_sample_fmt_: 采样格式
    //   0: 对齐字节（0 表示默认对齐）
    int buffer_size = av_samples_get_buffer_size(
        nullptr,
        target_ch_layout_.nb_channels,
        out_samples,
        target_sample_fmt_,
        0
    );
    
    if (buffer_size < 0) {
        checkFFmpegError(buffer_size, "计算缓冲区大小失败");
        return false;
    }
    
    // 分配输出缓冲区
    uint8_t* buffer = static_cast<uint8_t*>(av_malloc(buffer_size));
    if (buffer == nullptr) {
        LOG_ERROR("分配输出缓冲区失败");
        return false;
    }
    
    // swr_convert: 执行重采样
    // 
    // 参数：
    //   swr_ctx_: 重采样上下文
    //   &buffer: 输出缓冲区指针的指针
    //   out_samples: 输出样本数
    //   frame->data: 输入数据（可能是多个平面）
    //   frame->nb_samples: 输入样本数
    // 
    // 返回值：实际转换的样本数
    // 
    // 功能：
    //   - 采样率转换（如 48000Hz -> 44100Hz）
    //   - 采样格式转换（如 float -> s16）
    //   - 声道布局转换（如立体声 -> 单声道）
    //   - 平面格式转换（如 FLTP -> S16，打包格式）
    int converted_samples = swr_convert(
        swr_ctx_,
        &buffer,
        out_samples,
        const_cast<const uint8_t**>(frame->data),
        frame->nb_samples
    );
    
    if (converted_samples < 0) {
        checkFFmpegError(converted_samples, "重采样失败");
        av_free(buffer);
        return false;
    }
    
    // 重新计算实际输出的字节数
    int actual_buffer_size = av_samples_get_buffer_size(
        nullptr,
        target_ch_layout_.nb_channels,
        converted_samples,
        target_sample_fmt_,
        0
    );
    
    // 写入文件
    // PCM 数据是原始音频数据，可以直接写入文件
    // 播放 PCM 文件需要知道：采样率、采样格式、声道数
    // 
    // 播放方式（以 ffplay 为例）：
    //   ffplay -f s16le -ar 44100 -ac 2 output.pcm
    // 
    // 参数说明：
    //   -f s16le: 格式为 16 位有符号整数，小端字节序
    //   -ar 44100: 采样率 44100Hz
    //   -ac 2: 2 个声道（立体声）
    size_t written = fwrite(buffer, 1, actual_buffer_size, output_file);
    
    av_free(buffer);
    
    if (written != static_cast<size_t>(actual_buffer_size)) {
        LOG_ERROR("写入文件失败");
        return false;
    }
    
    return true;
}

void AudioDecoder::printDecoderInfo() const {
    if (codec_ctx_ == nullptr) {
        LOG_ERROR("解码器未初始化");
        return;
    }
    
    printSeparator("音频解码器信息");
    
    std::cout << "解码器名称: " << codec_->long_name << std::endl;
    std::cout << "解码器短名: " << codec_->name << std::endl;
    std::cout << std::endl;
    
    std::cout << "【输入格式】（编码音频）" << std::endl;
    std::cout << "采样率: " << codec_ctx_->sample_rate << " Hz" << std::endl;
    std::cout << "声道数: " << codec_ctx_->ch_layout.nb_channels << std::endl;
    std::cout << "采样格式: " << getSampleFormatName(codec_ctx_->sample_fmt) << std::endl;
    
    if (codec_ctx_->bit_rate > 0) {
        std::cout << "比特率: " << formatBitrate(codec_ctx_->bit_rate) << std::endl;
    }
    std::cout << std::endl;
    
    std::cout << "【输出格式】（PCM 数据）" << std::endl;
    std::cout << "采样率: " << target_sample_rate_ << " Hz" << std::endl;
    std::cout << "声道数: " << target_ch_layout_.nb_channels << std::endl;
    std::cout << "采样格式: " << getSampleFormatName(target_sample_fmt_) << std::endl;
    std::cout << std::endl;
}

void AudioDecoder::printFrameInfo(const AVFrame* frame) const {
    if (frame == nullptr) {
        return;
    }
    
    std::cout << "【音频帧信息】" << std::endl;
    std::cout << "样本数: " << frame->nb_samples << std::endl;
    std::cout << "采样率: " << frame->sample_rate << " Hz" << std::endl;
    std::cout << "声道数: " << frame->ch_layout.nb_channels << std::endl;
    std::cout << "采样格式: " << getSampleFormatName(static_cast<AVSampleFormat>(frame->format)) << std::endl;
    
    if (frame->pts != AV_NOPTS_VALUE) {
        // 音频帧的时间戳
        AVRational time_base = {1, frame->sample_rate};  // 音频时间基通常是 1/采样率
        double pts_sec = timestampToSeconds(frame->pts, time_base);
        std::cout << "时间戳: " << timestampToTimeString(frame->pts, time_base) 
                  << " (" << pts_sec << " 秒)" << std::endl;
    }
    
    // 帧的持续时间（秒）
    double duration = static_cast<double>(frame->nb_samples) / frame->sample_rate;
    std::cout << "持续时间: " << duration * 1000 << " 毫秒" << std::endl;
    std::cout << std::endl;
}

bool AudioDecoder::initResampler() {
    // ========================================================================
    // 创建重采样上下文
    // ========================================================================
    
    // swr_alloc: 分配重采样上下文
    swr_ctx_ = swr_alloc();
    if (swr_ctx_ == nullptr) {
        LOG_ERROR("分配重采样上下文失败");
        return false;
    }
    
    // ========================================================================
    // 设置重采样参数
    // ========================================================================
    
    // av_opt_set_*: 设置 AVOption 参数
    // SwrContext 使用 AVOption 系统进行配置
    
    // 输出声道布局
    av_opt_set_chlayout(swr_ctx_, "out_chlayout", &target_ch_layout_, 0);
    
    // 输出采样格式
    av_opt_set_sample_fmt(swr_ctx_, "out_sample_fmt", target_sample_fmt_, 0);
    
    // 输出采样率
    av_opt_set_int(swr_ctx_, "out_sample_rate", target_sample_rate_, 0);
    
    // 输入声道布局
    av_opt_set_chlayout(swr_ctx_, "in_chlayout", &codec_ctx_->ch_layout, 0);
    
    // 输入采样格式
    av_opt_set_sample_fmt(swr_ctx_, "in_sample_fmt", codec_ctx_->sample_fmt, 0);
    
    // 输入采样率
    av_opt_set_int(swr_ctx_, "in_sample_rate", codec_ctx_->sample_rate, 0);
    
    // ========================================================================
    // 初始化重采样上下文
    // ========================================================================
    
    // swr_init: 初始化重采样上下文
    // 
    // 功能：
    //   - 验证参数有效性
    //   - 分配内部缓冲区
    //   - 选择最优的重采样算法
    int ret = swr_init(swr_ctx_);
    if (!checkFFmpegError(ret, "初始化重采样器失败")) {
        safeFree(&swr_ctx_);
        return false;
    }
    
    LOG_INFO("重采样器初始化成功");
    
    return true;
}

} // namespace FFmpegLearning
