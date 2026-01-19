/**
 * ============================================================================
 * 文件: audio_decoder.h
 * 功能: 音频解码器类声明
 * ============================================================================
 * 说明：
 * 音频解码器的作用是将压缩的音频数据（如 AAC、MP3）解码为 PCM 原始数据。
 * 
 * 主要概念：
 * - 编码音频: 压缩的音频数据（AAC、MP3、Opus等），体积小但无法直接播放
 * - PCM 数据: 未压缩的原始音频数据，可以直接送到声卡播放
 * - 采样率（Sample Rate）: 每秒采样的次数（如 44100Hz 表示每秒 44100 个采样点）
 * - 采样格式（Sample Format）: 每个采样点的数据类型（如 S16 表示 16 位有符号整数）
 * - 声道（Channel）: 单声道、立体声、5.1 环绕等
 * 
 * 工作流程：
 * 1. 根据编解码器 ID 查找解码器
 * 2. 创建并配置解码器上下文
 * 3. 打开解码器
 * 4. 发送压缩数据包
 * 5. 接收解码后的 PCM 帧
 * 6. （可选）重采样为目标格式
 * ============================================================================
 */

#ifndef FFMPEG_LEARNING_AUDIO_DECODER_H
#define FFMPEG_LEARNING_AUDIO_DECODER_H

#include "common.h"

namespace FFmpegLearning {

/**
 * 音频解码器类
 */
class AudioDecoder {
public:
    AudioDecoder();
    ~AudioDecoder();
    
    // 禁用拷贝
    AudioDecoder(const AudioDecoder&) = delete;
    AudioDecoder& operator=(const AudioDecoder&) = delete;
    
    /**
     * 初始化解码器
     * 
     * @param codecpar 编解码器参数（从 AVStream 中获取）
     * @return 成功返回 true，失败返回 false
     * 
     * 执行步骤：
     * 1. 查找解码器
     * 2. 分配解码器上下文
     * 3. 从参数复制配置
     * 4. 打开解码器
     */
    bool init(const AVCodecParameters* codecpar);
    
    /**
     * 关闭解码器并释放资源
     */
    void close();
    
    /**
     * 解码音频数据包
     * 
     * @param packet 输入的压缩数据包（可以为 nullptr 表示刷新解码器）
     * @param frame 输出的解码帧（PCM 数据）
     * @return 成功返回 true，需要更多数据或结束返回 false
     * 
     * FFmpeg 解码流程：
     * 1. 调用 avcodec_send_packet() 发送压缩数据
     * 2. 循环调用 avcodec_receive_frame() 接收解码帧
     * 
     * 注意：
     * - 一个 packet 可能解码出多个 frame
     * - 需要循环调用 avcodec_receive_frame() 直到返回 EAGAIN
     */
    bool decode(AVPacket* packet, AVFrame* frame);
    
    /**
     * 将解码后的音频帧转换为目标格式并保存到文件
     * 
     * @param frame 解码后的音频帧
     * @param output_file 输出文件指针
     * @return 成功返回 true，失败返回 false
     * 
     * 功能：
     * - 重采样为目标格式（采样率、采样格式、声道布局）
     * - 写入 PCM 数据到文件
     */
    bool savePCMToFile(AVFrame* frame, FILE* output_file);
    
    /**
     * 打印解码器信息
     */
    void printDecoderInfo() const;
    
    /**
     * 打印音频帧信息
     * 
     * @param frame 音频帧
     */
    void printFrameInfo(const AVFrame* frame) const;
    
    /**
     * 获取解码器上下文（只读）
     */
    const AVCodecContext* getCodecContext() const { return codec_ctx_; }
    
private:
    /**
     * 初始化重采样器
     * 
     * 重采样器用于音频格式转换：
     * - 采样率转换（如 48000Hz -> 44100Hz）
     * - 采样格式转换（如 float -> s16）
     * - 声道布局转换（如立体声 -> 单声道）
     * 
     * @return 成功返回 true，失败返回 false
     */
    bool initResampler();
    
private:
    const AVCodec* codec_;           // 解码器（只读）
    AVCodecContext* codec_ctx_;      // 解码器上下文（核心对象）
    SwrContext* swr_ctx_;            // 重采样上下文（用于格式转换）
    
    // 目标输出格式（重采样目标）
    AVSampleFormat target_sample_fmt_;   // 目标采样格式
    int target_sample_rate_;             // 目标采样率
    AVChannelLayout target_ch_layout_;   // 目标声道布局
};

} // namespace FFmpegLearning

#endif // FFMPEG_LEARNING_AUDIO_DECODER_H
