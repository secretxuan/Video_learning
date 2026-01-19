/**
 * ============================================================================
 * 文件: common.h
 * 功能: 项目通用宏定义、类型别名和常量
 * ============================================================================
 * 说明：
 * 这个头文件包含了整个项目中通用的定义，所有模块都会包含此文件。
 * 主要内容包括：
 * 1. FFmpeg 库的头文件引入
 * 2. C++ 标准库的常用头文件
 * 3. 跨平台兼容性宏定义
 * 4. 常用的类型别名和常量
 * ============================================================================
 */

#ifndef FFMPEG_LEARNING_COMMON_H
#define FFMPEG_LEARNING_COMMON_H

// ============================================================================
// C++ 标准库
// ============================================================================

#include <iostream>      // 标准输入输出流
#include <string>        // 字符串类
#include <memory>        // 智能指针（shared_ptr, unique_ptr）
#include <vector>        // 动态数组
#include <cstdint>       // 固定宽度整数类型（int32_t, uint64_t等）
#include <cstring>       // C 字符串函数（memset, strlen等）
#include <cstdio>        // C 标准 I/O（printf, fopen等）

// ============================================================================
// FFmpeg C 库头文件
// ============================================================================

// 【重要】FFmpeg 是 C 语言库，需要使用 extern "C" 包裹
// 这样可以防止 C++ 编译器对函数名进行名称修饰（name mangling）
extern "C" {
    // libavformat: 封装格式处理
    // 功能：打开媒体文件、读取流信息、提取数据包
    #include <libavformat/avformat.h>
    
    // libavcodec: 编解码器
    // 功能：音视频编解码、查找解码器、配置解码参数
    #include <libavcodec/avcodec.h>
    
    // libavutil: 工具函数库
    // 功能：内存管理、错误处理、数学运算、日志系统
    #include <libavutil/avutil.h>
    #include <libavutil/imgutils.h>     // 图像工具（计算图像大小等）
    #include <libavutil/opt.h>          // AVOption 参数设置
    #include <libavutil/timestamp.h>    // 时间戳处理
    #include <libavutil/mathematics.h>  // 数学工具（时间基转换等）
    
    // libswscale: 图像缩放和像素格式转换
    // 功能：YUV转RGB、图像缩放、像素格式转换
    #include <libswscale/swscale.h>
    
    // libswresample: 音频重采样和格式转换
    // 功能：采样率转换、声道布局转换、样本格式转换
    #include <libswresample/swresample.h>
}

// ============================================================================
// 命名空间
// ============================================================================

// 项目统一使用此命名空间，避免命名冲突
namespace FFmpegLearning {

// ============================================================================
// 常量定义
// ============================================================================

// 音频输出格式：16位有符号整数 PCM
// 这是最常见的音频格式，每个采样点用 2 字节表示
constexpr AVSampleFormat AUDIO_OUTPUT_FORMAT = AV_SAMPLE_FMT_S16;

// 音频输出采样率：44.1kHz（CD 音质标准）
// 表示每秒采样 44100 次
constexpr int AUDIO_OUTPUT_SAMPLE_RATE = 44100;

// 视频输出像素格式：YUV420P
// Y 表示亮度，U/V 表示色度，420 表示色度采样是亮度的 1/4
// 这是最常见的视频原始格式
constexpr AVPixelFormat VIDEO_OUTPUT_FORMAT = AV_PIX_FMT_YUV420P;

// 错误信息缓冲区大小
// 用于存储 FFmpeg 错误描述字符串
constexpr size_t ERROR_BUFFER_SIZE = 1024;

// ============================================================================
// 类型别名（简化代码）
// ============================================================================

// 使用智能指针管理 FFmpeg 资源，避免内存泄漏
// 注意：这些智能指针需要配合自定义删除器使用
using AVFormatContextPtr = std::shared_ptr<AVFormatContext>;
using AVCodecContextPtr = std::shared_ptr<AVCodecContext>;
using AVFramePtr = std::shared_ptr<AVFrame>;
using AVPacketPtr = std::shared_ptr<AVPacket>;

// ============================================================================
// 平台兼容性宏
// ============================================================================

// Windows 平台特殊处理
#ifdef _WIN32
    // 禁用 Windows 上 fopen 等函数的安全警告
    #define _CRT_SECURE_NO_WARNINGS
    // Windows 上使用 \r\n 作为换行符
    #define LINE_ENDING "\r\n"
#else
    // Unix/Linux 使用 \n 作为换行符
    #define LINE_ENDING "\n"
#endif

// ============================================================================
// 调试宏
// ============================================================================

// Debug 模式下启用详细日志
#ifdef DEBUG
    #define LOG_DEBUG(fmt, ...) \
        fprintf(stderr, "[DEBUG] %s:%d - " fmt LINE_ENDING, \
                __FILE__, __LINE__, ##__VA_ARGS__)
#else
    // Release 模式下禁用调试日志
    #define LOG_DEBUG(fmt, ...) ((void)0)
#endif

// 普通信息日志（始终启用）
#define LOG_INFO(fmt, ...) \
    fprintf(stdout, "[INFO] " fmt LINE_ENDING, ##__VA_ARGS__)

// 错误日志（始终启用）
#define LOG_ERROR(fmt, ...) \
    fprintf(stderr, "[ERROR] %s:%d - " fmt LINE_ENDING, \
            __FILE__, __LINE__, ##__VA_ARGS__)

// ============================================================================
// 工具宏
// ============================================================================

// 安全释放指针并置为 nullptr
#define SAFE_FREE(ptr) \
    do { \
        if (ptr) { \
            free(ptr); \
            ptr = nullptr; \
        } \
    } while(0)

// 检查 FFmpeg 函数返回值，失败时跳转到清理代码
#define CHECK_FFMPEG_RET(ret, label) \
    do { \
        if ((ret) < 0) { \
            char errbuf[ERROR_BUFFER_SIZE]; \
            av_strerror(ret, errbuf, sizeof(errbuf)); \
            LOG_ERROR("FFmpeg error: %s", errbuf); \
            goto label; \
        } \
    } while(0)

} // namespace FFmpegLearning

#endif // FFMPEG_LEARNING_COMMON_H
