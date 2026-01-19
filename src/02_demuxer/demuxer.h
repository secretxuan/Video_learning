/**
 * ============================================================================
 * 文件: demuxer.h
 * 功能: 媒体文件解封装器类声明
 * ============================================================================
 * 说明：
 * 解封装器（Demuxer）的作用是从容器格式（如 MP4、AVI、MKV）中提取音视频流。
 * 
 * 主要概念：
 * - 容器格式（Container）: 存储音视频数据的文件格式（如 MP4）
 * - 流（Stream）: 容器中的独立数据轨道（如视频流、音频流、字幕流）
 * - 数据包（Packet）: 压缩的音视频数据单元（未解码）
 * 
 * 工作流程：
 * 1. 打开媒体文件
 * 2. 读取流信息
 * 3. 循环读取数据包
 * 4. 关闭文件
 * ============================================================================
 */

#ifndef FFMPEG_LEARNING_DEMUXER_H
#define FFMPEG_LEARNING_DEMUXER_H

#include "common.h"

namespace FFmpegLearning {

/**
 * 媒体文件解封装器类
 * 
 * 职责：
 * - 打开和关闭媒体文件
 * - 解析和输出流信息
 * - 提取音视频数据包
 */
class Demuxer {
public:
    /**
     * 构造函数
     */
    Demuxer();
    
    /**
     * 析构函数
     * 自动释放资源
     */
    ~Demuxer();
    
    // 禁用拷贝（避免资源重复释放）
    Demuxer(const Demuxer&) = delete;
    Demuxer& operator=(const Demuxer&) = delete;
    
    /**
     * 打开媒体文件
     * 
     * @param filename 文件路径
     * @return 成功返回 true，失败返回 false
     * 
     * 执行步骤：
     * 1. 分配 AVFormatContext
     * 2. 打开输入文件
     * 3. 读取流信息
     * 4. 查找音视频流索引
     */
    bool open(const char* filename);
    
    /**
     * 关闭文件并释放资源
     */
    void close();
    
    /**
     * 获取音频流索引
     * 
     * @return 音频流索引，如果没有音频流返回 -1
     */
    int getAudioStreamIndex() const { return audio_stream_index_; }
    
    /**
     * 获取视频流索引
     * 
     * @return 视频流索引，如果没有视频流返回 -1
     */
    int getVideoStreamIndex() const { return video_stream_index_; }
    
    /**
     * 获取音频流对象
     * 
     * @return 音频流指针，如果没有音频流返回 nullptr
     */
    AVStream* getAudioStream() const;
    
    /**
     * 获取视频流对象
     * 
     * @return 视频流指针，如果没有视频流返回 nullptr
     */
    AVStream* getVideoStream() const;
    
    /**
     * 读取下一个数据包
     * 
     * @param packet 输出参数，读取到的数据包
     * @return 成功返回 true，文件结束或出错返回 false
     * 
     * 注意：
     * - 使用完 packet 后必须调用 av_packet_unref() 释放
     * - packet->stream_index 表示数据包属于哪个流
     */
    bool readPacket(AVPacket* packet);
    
    /**
     * 打印文件基本信息
     * 
     * 包括：
     * - 文件路径
     * - 文件大小
     * - 总时长
     * - 比特率
     * - 流数量
     */
    void printFileInfo() const;
    
    /**
     * 打印所有流的详细信息
     * 
     * 对于每个流输出：
     * - 流索引
     * - 流类型（音频/视频/字幕）
     * - 编解码器信息
     * - 比特率、分辨率、采样率等参数
     */
    void printStreamInfo() const;
    
    /**
     * 打印元数据（标签信息）
     * 
     * 元数据示例：
     * - 标题（title）
     * - 艺术家（artist）
     * - 专辑（album）
     * - 创建时间（creation_time）
     */
    void printMetadata() const;
    
private:
    /**
     * 查找音频和视频流索引
     * 
     * @return 成功返回 true，失败返回 false
     * 
     * 方法：
     * 1. 遍历所有流
     * 2. 检查每个流的类型（codec_type）
     * 3. 记录第一个音频流和第一个视频流的索引
     */
    bool findStreamIndices();
    
    /**
     * 打印单个流的信息（内部辅助函数）
     * 
     * @param stream_index 流索引
     */
    void printSingleStreamInfo(int stream_index) const;
    
private:
    AVFormatContext* format_ctx_;    // 封装格式上下文（核心对象）
    int audio_stream_index_;         // 音频流索引（-1 表示无音频）
    int video_stream_index_;         // 视频流索引（-1 表示无视频）
    std::string filename_;           // 文件路径（用于输出信息）
};

} // namespace FFmpegLearning

#endif // FFMPEG_LEARNING_DEMUXER_H
