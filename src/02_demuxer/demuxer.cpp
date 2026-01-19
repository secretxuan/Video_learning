/**
 * ============================================================================
 * 文件: demuxer.cpp
 * 功能: 媒体文件解封装器类实现
 * ============================================================================
 */

#include "demuxer.h"
#include "utils.h"

namespace FFmpegLearning {

Demuxer::Demuxer()
    : format_ctx_(nullptr)
    , audio_stream_index_(-1)
    , video_stream_index_(-1)
{
    // 构造函数：初始化所有成员变量为默认值
}

Demuxer::~Demuxer() {
    // 析构函数：确保资源被释放
    close();
}

bool Demuxer::open(const char* filename) {
    // 参数检查
    if (filename == nullptr || strlen(filename) == 0) {
        LOG_ERROR("文件名为空");
        return false;
    }
    
    // 保存文件名
    filename_ = filename;
    
    LOG_INFO("正在打开文件: %s", filename);
    
    // ========================================================================
    // 步骤 1: 打开输入文件
    // ========================================================================
    
    // avformat_open_input: 打开媒体文件并读取文件头
    // 参数说明：
    //   &format_ctx_: 输出参数，函数会分配 AVFormatContext 并填充基本信息
    //   filename: 文件路径（支持本地文件和网络 URL）
    //   nullptr: 输入格式（nullptr 表示自动检测）
    //   nullptr: 格式选项（nullptr 表示使用默认值）
    // 
    // 返回值：
    //   0: 成功
    //   负数: 错误码（如 AVERROR(ENOENT) 表示文件不存在）
    int ret = avformat_open_input(&format_ctx_, filename, nullptr, nullptr);
    if (!checkFFmpegError(ret, "打开文件失败")) {
        return false;
    }
    
    LOG_INFO("文件打开成功");
    
    // ========================================================================
    // 步骤 2: 读取流信息
    // ========================================================================
    
    // avformat_find_stream_info: 读取媒体文件的流信息
    // 
    // 为什么需要这个函数？
    // - 有些容器格式（如 MPEG-TS）的头部信息不完整
    // - 需要读取一部分媒体数据才能确定流参数
    // 
    // 功能：
    // - 读取若干帧数据
    // - 确定编解码器类型
    // - 填充流参数（分辨率、采样率、比特率等）
    // 
    // 参数说明：
    //   format_ctx_: 封装格式上下文
    //   nullptr: 选项（nullptr 表示使用默认值）
    // 
    // 注意：这个函数可能需要读取较多数据，耗时较长
    LOG_INFO("正在读取流信息...");
    ret = avformat_find_stream_info(format_ctx_, nullptr);
    if (!checkFFmpegError(ret, "读取流信息失败")) {
        close();
        return false;
    }
    
    LOG_INFO("流信息读取成功");
    
    // ========================================================================
    // 步骤 3: 查找音视频流索引
    // ========================================================================
    
    if (!findStreamIndices()) {
        LOG_ERROR("未找到音频或视频流");
        close();
        return false;
    }
    
    return true;
}

void Demuxer::close() {
    // 使用工具函数安全释放资源
    safeFree(&format_ctx_);
    
    // 重置索引
    audio_stream_index_ = -1;
    video_stream_index_ = -1;
}

AVStream* Demuxer::getAudioStream() const {
    if (format_ctx_ == nullptr || audio_stream_index_ < 0) {
        return nullptr;
    }
    
    return format_ctx_->streams[audio_stream_index_];
}

AVStream* Demuxer::getVideoStream() const {
    if (format_ctx_ == nullptr || video_stream_index_ < 0) {
        return nullptr;
    }
    
    return format_ctx_->streams[video_stream_index_];
}

bool Demuxer::readPacket(AVPacket* packet) {
    if (format_ctx_ == nullptr || packet == nullptr) {
        return false;
    }
    
    // av_read_frame: 从媒体文件中读取下一个数据包
    // 
    // 参数说明：
    //   format_ctx_: 封装格式上下文
    //   packet: 输出参数，读取到的数据包
    // 
    // 返回值：
    //   0: 成功读取
    //   AVERROR_EOF: 文件结束
    //   其他负数: 错误
    // 
    // 工作原理：
    // 1. 从文件中读取数据
    // 2. 根据容器格式解析出一个完整的数据包
    // 3. 填充 packet 的各个字段：
    //    - data: 压缩数据
    //    - size: 数据大小
    //    - stream_index: 所属流的索引
    //    - pts: 显示时间戳
    //    - dts: 解码时间戳
    // 
    // 注意：
    // - 每次调用会分配内存，使用完必须调用 av_packet_unref() 释放
    // - 数据包顺序可能不是按时间戳排序的（取决于容器格式）
    int ret = av_read_frame(format_ctx_, packet);
    
    if (ret == AVERROR_EOF) {
        // 文件结束（不是错误）
        return false;
    }
    
    if (ret < 0) {
        // 读取错误
        checkFFmpegError(ret, "读取数据包失败");
        return false;
    }
    
    return true;
}

bool Demuxer::findStreamIndices() {
    if (format_ctx_ == nullptr) {
        return false;
    }
    
    // 也可以使用 FFmpeg 提供的辅助函数：
    // av_find_best_stream() 自动查找"最佳"流
    // 这里为了学习目的，手动遍历查找
    
    LOG_INFO("正在查找音视频流...");
    
    // 遍历所有流
    // format_ctx_->nb_streams: 流的数量
    // format_ctx_->streams: 流数组
    for (unsigned int i = 0; i < format_ctx_->nb_streams; i++) {
        AVStream* stream = format_ctx_->streams[i];
        
        // 获取流的编解码器参数
        // codecpar: codec parameters（编解码器参数）
        AVCodecParameters* codecpar = stream->codecpar;
        
        // 检查流类型
        // codec_type: 编解码器类型（音频/视频/字幕等）
        if (codecpar->codec_type == AVMEDIA_TYPE_AUDIO) {
            // 音频流
            if (audio_stream_index_ < 0) {
                // 记录第一个音频流
                audio_stream_index_ = i;
                LOG_INFO("找到音频流 [索引 %d]: %s", 
                         i, getCodecName(codecpar->codec_id).c_str());
            }
        } else if (codecpar->codec_type == AVMEDIA_TYPE_VIDEO) {
            // 视频流
            if (video_stream_index_ < 0) {
                // 记录第一个视频流
                video_stream_index_ = i;
                LOG_INFO("找到视频流 [索引 %d]: %s", 
                         i, getCodecName(codecpar->codec_id).c_str());
            }
        }
    }
    
    // 检查是否至少找到一个流
    if (audio_stream_index_ < 0 && video_stream_index_ < 0) {
        LOG_ERROR("未找到任何音频或视频流");
        return false;
    }
    
    return true;
}

void Demuxer::printFileInfo() const {
    if (format_ctx_ == nullptr) {
        LOG_ERROR("未打开任何文件");
        return;
    }
    
    printSeparator("文件基本信息");
    
    // 文件路径
    std::cout << "文件名称: " << filename_ << std::endl;
    
    // 容器格式名称
    // format_ctx_->iformat->name: 短名称（如 "mov,mp4,m4a"）
    // format_ctx_->iformat->long_name: 长名称（如 "QuickTime / MOV"）
    std::cout << "容器格式: " << format_ctx_->iformat->long_name 
              << " (" << format_ctx_->iformat->name << ")" << std::endl;
    
    // 总时长（微秒）
    // AV_TIME_BASE = 1000000（1秒 = 1000000 微秒）
    if (format_ctx_->duration != AV_NOPTS_VALUE) {
        double duration_sec = static_cast<double>(format_ctx_->duration) / AV_TIME_BASE;
        std::cout << "总时长: " << secondsToTimeString(duration_sec) 
                  << " (" << duration_sec << " 秒)" << std::endl;
    }
    
    // 比特率（比特/秒）
    if (format_ctx_->bit_rate > 0) {
        std::cout << "比特率: " << formatBitrate(format_ctx_->bit_rate) << std::endl;
    }
    
    // 流数量
    std::cout << "流数量: " << format_ctx_->nb_streams << std::endl;
    
    std::cout << std::endl;
}

void Demuxer::printStreamInfo() const {
    if (format_ctx_ == nullptr) {
        LOG_ERROR("未打开任何文件");
        return;
    }
    
    printSeparator("流详细信息");
    
    // 遍历所有流
    for (unsigned int i = 0; i < format_ctx_->nb_streams; i++) {
        printSingleStreamInfo(i);
    }
}

void Demuxer::printSingleStreamInfo(int stream_index) const {
    AVStream* stream = format_ctx_->streams[stream_index];
    AVCodecParameters* codecpar = stream->codecpar;
    
    std::cout << "----------------------------------------" << std::endl;
    std::cout << "流索引: " << stream_index;
    
    // 标记主要流
    if (stream_index == audio_stream_index_) {
        std::cout << " [主音频流]";
    } else if (stream_index == video_stream_index_) {
        std::cout << " [主视频流]";
    }
    std::cout << std::endl;
    
    // 流类型
    const char* media_type;
    switch (codecpar->codec_type) {
        case AVMEDIA_TYPE_VIDEO:    media_type = "视频"; break;
        case AVMEDIA_TYPE_AUDIO:    media_type = "音频"; break;
        case AVMEDIA_TYPE_SUBTITLE: media_type = "字幕"; break;
        case AVMEDIA_TYPE_DATA:     media_type = "数据"; break;
        default:                    media_type = "未知"; break;
    }
    std::cout << "流类型: " << media_type << std::endl;
    
    // 编解码器
    std::cout << "编解码器: " << getCodecName(codecpar->codec_id) << std::endl;
    
    // 比特率
    if (codecpar->bit_rate > 0) {
        std::cout << "比特率: " << formatBitrate(codecpar->bit_rate) << std::endl;
    }
    
    // 根据类型输出详细参数
    if (codecpar->codec_type == AVMEDIA_TYPE_VIDEO) {
        // 视频流参数
        std::cout << "分辨率: " << codecpar->width << "x" << codecpar->height << std::endl;
        std::cout << "像素格式: " << getPixelFormatName(static_cast<AVPixelFormat>(codecpar->format)) << std::endl;
        
        // 帧率
        // avg_frame_rate: 平均帧率（分数形式）
        AVRational frame_rate = stream->avg_frame_rate;
        if (frame_rate.den > 0) {
            double fps = av_q2d(frame_rate);  // 转换为浮点数
            std::cout << "帧率: " << fps << " fps" << std::endl;
        }
        
    } else if (codecpar->codec_type == AVMEDIA_TYPE_AUDIO) {
        // 音频流参数
        std::cout << "采样率: " << codecpar->sample_rate << " Hz" << std::endl;
        std::cout << "声道数: " << codecpar->ch_layout.nb_channels << std::endl;
        std::cout << "采样格式: " << getSampleFormatName(static_cast<AVSampleFormat>(codecpar->format)) << std::endl;
    }
    
    // 时间基
    // time_base: 时间戳的单位（分数形式）
    std::cout << "时间基: " << stream->time_base.num << "/" << stream->time_base.den << std::endl;
    
    // 时长
    if (stream->duration != AV_NOPTS_VALUE) {
        double duration = timestampToSeconds(stream->duration, stream->time_base);
        std::cout << "时长: " << secondsToTimeString(duration) << std::endl;
    }
    
    std::cout << std::endl;
}

void Demuxer::printMetadata() const {
    if (format_ctx_ == nullptr) {
        LOG_ERROR("未打开任何文件");
        return;
    }
    
    // 元数据（Metadata）是存储在文件中的标签信息
    // 例如：标题、作者、创建时间等
    AVDictionary* metadata = format_ctx_->metadata;
    
    if (metadata == nullptr || av_dict_count(metadata) == 0) {
        std::cout << "无元数据信息" << std::endl;
        return;
    }
    
    printSeparator("文件元数据");
    
    // 遍历所有元数据条目
    // av_dict_iterate: 遍历字典（metadata 以字典形式存储）
    const AVDictionaryEntry* entry = nullptr;
    while ((entry = av_dict_iterate(metadata, entry))) {
        // entry->key: 键（如 "title"）
        // entry->value: 值（如 "My Video"）
        std::cout << entry->key << ": " << entry->value << std::endl;
    }
    
    std::cout << std::endl;
}

} // namespace FFmpegLearning
