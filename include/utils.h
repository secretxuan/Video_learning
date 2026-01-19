/**
 * ============================================================================
 * 文件: utils.h
 * 功能: 工具函数声明
 * ============================================================================
 * 说明：
 * 这个头文件声明了整个项目中通用的工具函数，主要包括：
 * 1. FFmpeg 错误处理和日志输出
 * 2. 时间戳转换和格式化
 * 3. 资源安全释放
 * 4. 字符串处理工具
 * 
 * 所有函数都在 FFmpegLearning 命名空间中
 * ============================================================================
 */

#ifndef FFMPEG_LEARNING_UTILS_H
#define FFMPEG_LEARNING_UTILS_H

#include "common.h"

namespace FFmpegLearning {

// ============================================================================
// 错误处理函数
// ============================================================================

/**
 * 检查 FFmpeg 函数返回值并输出错误信息
 * 
 * @param ret FFmpeg 函数的返回值（负数表示错误）
 * @param context 错误发生的上下文描述（如 "打开文件失败"）
 * @return 如果没有错误返回 true，有错误返回 false
 * 
 * 使用示例：
 *   int ret = avformat_open_input(&fmt_ctx, filename, nullptr, nullptr);
 *   if (!checkFFmpegError(ret, "打开媒体文件")) {
 *       return -1;
 *   }
 */
bool checkFFmpegError(int ret, const char* context);

/**
 * 将 FFmpeg 错误码转换为可读的错误描述字符串
 * 
 * @param errnum FFmpeg 错误码（负数）
 * @return 错误描述字符串（如 "Invalid data found when processing input"）
 * 
 * 使用示例：
 *   int ret = av_read_frame(fmt_ctx, &packet);
 *   if (ret < 0) {
 *       std::cout << "读取数据包失败: " << getFFmpegErrorString(ret) << std::endl;
 *   }
 */
std::string getFFmpegErrorString(int errnum);

// ============================================================================
// 时间戳处理函数
// ============================================================================

/**
 * 将 FFmpeg 时间戳转换为秒（浮点数）
 * 
 * @param timestamp 时间戳（整数，单位由 time_base 决定）
 * @param time_base 时间基（分数形式，如 1/90000）
 * @return 转换后的秒数（浮点数）
 * 
 * FFmpeg 中的时间戳说明：
 * - PTS (Presentation Time Stamp): 显示时间戳，表示何时显示这一帧
 * - DTS (Decode Time Stamp): 解码时间戳，表示何时解码这一帧
 * - time_base: 时间基，表示时间戳的单位（如 1/90000 表示每个单位是 1/90000 秒）
 * 
 * 计算公式：秒 = timestamp * time_base.num / time_base.den
 * 
 * 使用示例：
 *   AVStream* stream = fmt_ctx->streams[video_index];
 *   double pts_seconds = timestampToSeconds(frame->pts, stream->time_base);
 *   std::cout << "当前帧时间: " << pts_seconds << " 秒" << std::endl;
 */
double timestampToSeconds(int64_t timestamp, AVRational time_base);

/**
 * 将时间戳转换为易读的时间字符串（格式：HH:MM:SS.mmm）
 * 
 * @param timestamp 时间戳
 * @param time_base 时间基
 * @return 格式化的时间字符串（如 "00:01:23.456"）
 * 
 * 使用示例：
 *   std::string time_str = timestampToTimeString(frame->pts, stream->time_base);
 *   std::cout << "播放时间: " << time_str << std::endl;
 */
std::string timestampToTimeString(int64_t timestamp, AVRational time_base);

/**
 * 将秒数转换为时间字符串（格式：HH:MM:SS.mmm）
 * 
 * @param seconds 秒数（浮点数）
 * @return 格式化的时间字符串
 * 
 * 使用示例：
 *   double duration = 123.456;
 *   std::cout << "时长: " << secondsToTimeString(duration) << std::endl;
 *   // 输出: 时长: 00:02:03.456
 */
std::string secondsToTimeString(double seconds);

// ============================================================================
// 资源管理函数
// ============================================================================

/**
 * 安全释放 AVFormatContext 资源
 * 
 * @param fmt_ctx 封装格式上下文指针的指针（传入 &fmt_ctx）
 * 
 * 说明：
 * - 会调用 avformat_close_input 关闭文件并释放资源
 * - 自动将指针置为 nullptr，防止重复释放
 * 
 * 使用示例：
 *   AVFormatContext* fmt_ctx = nullptr;
 *   avformat_open_input(&fmt_ctx, filename, nullptr, nullptr);
 *   // ... 使用 fmt_ctx ...
 *   safeFree(&fmt_ctx);  // 安全释放
 */
void safeFree(AVFormatContext** fmt_ctx);

/**
 * 安全释放 AVCodecContext 资源
 * 
 * @param codec_ctx 解码器上下文指针的指针
 */
void safeFree(AVCodecContext** codec_ctx);

/**
 * 安全释放 AVFrame 资源
 * 
 * @param frame 帧数据指针的指针
 * 
 * 说明：
 * - AVFrame 包含解码后的音视频数据
 * - 会调用 av_frame_free 释放内部缓冲区和结构体本身
 */
void safeFree(AVFrame** frame);

/**
 * 安全释放 AVPacket 资源
 * 
 * @param packet 数据包指针
 * 
 * 说明：
 * - AVPacket 包含压缩的音视频数据
 * - 会调用 av_packet_unref 释放内部缓冲区（但不释放结构体本身）
 */
void safeFree(AVPacket* packet);

/**
 * 安全释放 SwrContext 资源（音频重采样上下文）
 * 
 * @param swr_ctx 重采样上下文指针的指针
 */
void safeFree(SwrContext** swr_ctx);

/**
 * 安全释放 SwsContext 资源（图像格式转换上下文）
 * 
 * @param sws_ctx 格式转换上下文指针的指针
 */
void safeFree(SwsContext** sws_ctx);

// ============================================================================
// 媒体信息格式化函数
// ============================================================================

/**
 * 获取采样格式的名称字符串
 * 
 * @param format 采样格式枚举值（如 AV_SAMPLE_FMT_S16）
 * @return 格式名称（如 "s16" 表示 16 位有符号整数）
 * 
 * 常见采样格式：
 * - AV_SAMPLE_FMT_U8:  无符号 8 位整数
 * - AV_SAMPLE_FMT_S16: 有符号 16 位整数（最常用）
 * - AV_SAMPLE_FMT_S32: 有符号 32 位整数
 * - AV_SAMPLE_FMT_FLT: 32 位浮点数
 * - AV_SAMPLE_FMT_FLTP: 32 位浮点数（平面格式，每个声道单独存储）
 */
std::string getSampleFormatName(AVSampleFormat format);

/**
 * 获取像素格式的名称字符串
 * 
 * @param format 像素格式枚举值（如 AV_PIX_FMT_YUV420P）
 * @return 格式名称（如 "yuv420p"）
 * 
 * 常见像素格式：
 * - AV_PIX_FMT_YUV420P: YUV 4:2:0 平面格式（最常用）
 * - AV_PIX_FMT_RGB24:   RGB 24 位打包格式
 * - AV_PIX_FMT_NV12:    YUV 4:2:0 半平面格式
 */
std::string getPixelFormatName(AVPixelFormat format);

/**
 * 获取编解码器的名称
 * 
 * @param codec_id 编解码器 ID（如 AV_CODEC_ID_H264）
 * @return 编解码器名称（如 "h264"）
 */
std::string getCodecName(AVCodecID codec_id);

/**
 * 格式化文件大小为易读字符串
 * 
 * @param size_bytes 文件大小（字节）
 * @return 格式化后的字符串（如 "1.5 MB"）
 * 
 * 使用示例：
 *   int64_t file_size = 1536000;
 *   std::cout << "文件大小: " << formatFileSize(file_size) << std::endl;
 *   // 输出: 文件大小: 1.46 MB
 */
std::string formatFileSize(int64_t size_bytes);

/**
 * 格式化比特率为易读字符串
 * 
 * @param bitrate 比特率（比特/秒）
 * @return 格式化后的字符串（如 "128 kbps"）
 */
std::string formatBitrate(int64_t bitrate);

// ============================================================================
// 日志和调试函数
// ============================================================================

/**
 * 设置 FFmpeg 日志级别
 * 
 * @param level 日志级别
 * 
 * FFmpeg 日志级别（从详细到简略）：
 * - AV_LOG_TRACE:   最详细的调试信息
 * - AV_LOG_DEBUG:   调试信息
 * - AV_LOG_VERBOSE: 详细信息
 * - AV_LOG_INFO:    一般信息（默认）
 * - AV_LOG_WARNING: 警告信息
 * - AV_LOG_ERROR:   错误信息
 * - AV_LOG_FATAL:   致命错误
 * - AV_LOG_PANIC:   严重错误（会导致程序崩溃）
 * - AV_LOG_QUIET:   静默（不输出任何日志）
 */
void setFFmpegLogLevel(int level);

/**
 * 打印分隔线（用于美化输出）
 * 
 * @param title 分隔线中间的标题（可选）
 * 
 * 使用示例：
 *   printSeparator("音频流信息");
 *   // 输出: ==================== 音频流信息 ====================
 */
void printSeparator(const char* title = nullptr);

} // namespace FFmpegLearning

#endif // FFMPEG_LEARNING_UTILS_H
