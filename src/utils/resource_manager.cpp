/**
 * ============================================================================
 * 文件: resource_manager.cpp
 * 功能: FFmpeg 资源安全释放函数实现
 * ============================================================================
 * 说明：
 * FFmpeg 的资源管理非常重要，内存泄漏是常见问题。
 * 这个文件提供了统一的资源释放接口，确保：
 * 1. 释放前检查指针是否为空
 * 2. 释放后将指针置为 nullptr，防止重复释放
 * 3. 使用正确的 FFmpeg API 释放资源
 * ============================================================================
 */

#include "utils.h"

namespace FFmpegLearning {

void safeFree(AVFormatContext** fmt_ctx) {
    // 检查是否为空指针
    if (fmt_ctx == nullptr || *fmt_ctx == nullptr) {
        return;  // 已经是空，无需释放
    }
    
    // avformat_close_input: 关闭输入文件并释放 AVFormatContext
    // 功能：
    // 1. 关闭文件句柄
    // 2. 释放所有流信息（streams）
    // 3. 释放元数据（metadata）
    // 4. 释放 AVFormatContext 结构体本身
    // 5. 自动将传入的指针置为 nullptr
    avformat_close_input(fmt_ctx);
    
    // 注意：avformat_close_input 会自动将 *fmt_ctx 置为 nullptr
    // 所以不需要手动 *fmt_ctx = nullptr
}

void safeFree(AVCodecContext** codec_ctx) {
    if (codec_ctx == nullptr || *codec_ctx == nullptr) {
        return;
    }
    
    // avcodec_free_context: 释放解码器上下文
    // 功能：
    // 1. 关闭解码器（如果已打开）
    // 2. 释放内部缓冲区
    // 3. 释放 AVCodecContext 结构体
    // 4. 自动将传入的指针置为 nullptr
    avcodec_free_context(codec_ctx);
}

void safeFree(AVFrame** frame) {
    if (frame == nullptr || *frame == nullptr) {
        return;
    }
    
    // av_frame_free: 释放 AVFrame 及其内部数据
    // 功能：
    // 1. 释放 frame->data[] 指向的音视频数据缓冲区
    // 2. 释放 AVFrame 结构体本身
    // 3. 自动将传入的指针置为 nullptr
    // 
    // 注意：AVFrame 可以通过两种方式分配数据：
    // - av_frame_alloc() + av_frame_get_buffer(): 数据由 FFmpeg 管理
    // - av_frame_alloc() + 手动设置 data[]: 数据由用户管理
    // av_frame_free() 会自动处理这两种情况
    av_frame_free(frame);
}

void safeFree(AVPacket* packet) {
    if (packet == nullptr) {
        return;
    }
    
    // av_packet_unref: 释放 AVPacket 的内部数据（但不释放结构体本身）
    // 功能：
    // 1. 释放 packet->data 指向的压缩数据缓冲区
    // 2. 释放 side_data（附加数据）
    // 3. 将 packet 的所有字段重置为默认值
    // 
    // 注意：
    // - 这个函数不释放 AVPacket 结构体本身
    // - 如果 AVPacket 是通过 av_packet_alloc() 分配的，
    //   还需要调用 av_packet_free() 释放结构体
    av_packet_unref(packet);
    
    // 如果需要完全释放（包括结构体），使用：
    // av_packet_free(&packet);
}

void safeFree(SwrContext** swr_ctx) {
    if (swr_ctx == nullptr || *swr_ctx == nullptr) {
        return;
    }
    
    // swr_free: 释放音频重采样上下文
    // 功能：
    // 1. 释放重采样缓冲区
    // 2. 释放 SwrContext 结构体
    // 3. 自动将传入的指针置为 nullptr
    // 
    // SwrContext 用于音频格式转换：
    // - 采样率转换（如 48kHz -> 44.1kHz）
    // - 声道布局转换（如立体声 -> 单声道）
    // - 样本格式转换（如 float -> s16）
    swr_free(swr_ctx);
}

void safeFree(SwsContext** sws_ctx) {
    if (sws_ctx == nullptr || *sws_ctx == nullptr) {
        return;
    }
    
    // sws_freeContext: 释放图像格式转换上下文
    // 功能：
    // 1. 释放缩放/转换缓冲区
    // 2. 释放 SwsContext 结构体
    // 
    // SwsContext 用于图像处理：
    // - 像素格式转换（如 YUV420P -> RGB24）
    // - 图像缩放（如 1920x1080 -> 1280x720）
    // - 图像裁剪
    sws_freeContext(*sws_ctx);
    
    // 注意：sws_freeContext 不会自动置空指针，需要手动设置
    *sws_ctx = nullptr;
}

} // namespace FFmpegLearning
