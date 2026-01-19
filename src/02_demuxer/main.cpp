/**
 * ============================================================================
 * 模块 2: 媒体文件解封装
 * ============================================================================
 * 学习目标：
 * 1. 理解容器格式和流的概念
 * 2. 学会打开媒体文件并读取基本信息
 * 3. 掌握如何提取音视频数据包
 * 4. 了解时间戳和时间基的作用
 * 
 * 运行方式：
 *   ./02_demuxer <媒体文件路径>
 * 
 * 示例：
 *   ./02_demuxer /path/to/video.mp4
 * ============================================================================
 */

#include "demuxer.h"
#include "utils.h"

using namespace FFmpegLearning;

/**
 * 演示读取数据包的过程
 * 
 * @param demuxer 解封装器对象
 * @param max_packets 最多读取的数据包数量
 */
void demonstratePacketReading(Demuxer& demuxer, int max_packets = 20) {
    printSeparator("数据包读取演示");
    
    std::cout << "读取前 " << max_packets << " 个数据包..." << std::endl;
    std::cout << std::endl;
    
    // 分配数据包
    // av_packet_alloc: 分配 AVPacket 结构体并初始化为默认值
    AVPacket* packet = av_packet_alloc();
    if (packet == nullptr) {
        LOG_ERROR("分配数据包失败");
        return;
    }
    
    // 统计变量
    int packet_count = 0;
    int audio_packet_count = 0;
    int video_packet_count = 0;
    
    int audio_index = demuxer.getAudioStreamIndex();
    int video_index = demuxer.getVideoStreamIndex();
    
    // 读取数据包
    while (packet_count < max_packets && demuxer.readPacket(packet)) {
        packet_count++;
        
        // 判断数据包类型
        const char* packet_type;
        if (packet->stream_index == audio_index) {
            packet_type = "音频";
            audio_packet_count++;
        } else if (packet->stream_index == video_index) {
            packet_type = "视频";
            video_packet_count++;
        } else {
            packet_type = "其他";
        }
        
        // 获取对应的流
        AVStream* stream = nullptr;
        if (packet->stream_index == audio_index) {
            stream = demuxer.getAudioStream();
        } else if (packet->stream_index == video_index) {
            stream = demuxer.getVideoStream();
        }
        
        // 输出数据包信息
        std::cout << "数据包 #" << packet_count << ":" << std::endl;
        std::cout << "  类型: " << packet_type << " (流索引: " << packet->stream_index << ")" << std::endl;
        std::cout << "  大小: " << formatFileSize(packet->size) << " (" << packet->size << " 字节)" << std::endl;
        
        // 时间戳信息
        if (stream != nullptr) {
            // PTS (Presentation Time Stamp): 显示时间戳
            // 表示这个数据包应该在什么时间显示
            if (packet->pts != AV_NOPTS_VALUE) {
                std::string pts_time = timestampToTimeString(packet->pts, stream->time_base);
                std::cout << "  PTS: " << packet->pts << " (" << pts_time << ")" << std::endl;
            }
            
            // DTS (Decode Time Stamp): 解码时间戳
            // 表示这个数据包应该在什么时间解码
            // 注意：对于B帧（双向预测帧），DTS 可能小于 PTS
            if (packet->dts != AV_NOPTS_VALUE) {
                std::string dts_time = timestampToTimeString(packet->dts, stream->time_base);
                std::cout << "  DTS: " << packet->dts << " (" << dts_time << ")" << std::endl;
            }
            
            // 持续时间
            if (packet->duration > 0) {
                double duration = timestampToSeconds(packet->duration, stream->time_base);
                std::cout << "  持续时间: " << duration * 1000 << " 毫秒" << std::endl;
            }
        }
        
        // 数据包标志
        // AV_PKT_FLAG_KEY: 关键帧标志
        // 关键帧（I帧）是独立的，不依赖其他帧即可解码
        if (packet->flags & AV_PKT_FLAG_KEY) {
            std::cout << "  [关键帧]" << std::endl;
        }
        
        std::cout << std::endl;
        
        // 释放数据包的数据（但不释放结构体本身）
        // 这样可以重用 packet 结构体，避免重复分配
        av_packet_unref(packet);
    }
    
    // 输出统计信息
    printSeparator("统计信息");
    std::cout << "总数据包数: " << packet_count << std::endl;
    std::cout << "音频数据包: " << audio_packet_count << std::endl;
    std::cout << "视频数据包: " << video_packet_count << std::endl;
    std::cout << std::endl;
    
    // 释放数据包结构体
    av_packet_free(&packet);
}

/**
 * 主函数
 */
int main(int argc, char* argv[]) {
    // 检查命令行参数
    if (argc < 2) {
        std::cout << "用法: " << argv[0] << " <媒体文件路径>" << std::endl;
        std::cout << std::endl;
        std::cout << "示例:" << std::endl;
        std::cout << "  " << argv[0] << " sample.mp4" << std::endl;
        std::cout << "  " << argv[0] << " music.mp3" << std::endl;
        return 1;
    }
    
    const char* filename = argv[1];
    
    std::cout << std::endl;
    printSeparator("媒体文件解封装学习模块");
    std::cout << std::endl;
    
    // 设置 FFmpeg 日志级别
    setFFmpegLogLevel(AV_LOG_ERROR);  // 只显示错误信息，避免干扰学习输出
    
    // 创建解封装器
    Demuxer demuxer;
    
    // ========================================================================
    // 步骤 1: 打开文件
    // ========================================================================
    
    if (!demuxer.open(filename)) {
        LOG_ERROR("无法打开文件: %s", filename);
        return 1;
    }
    
    std::cout << "✅ 文件打开成功!" << std::endl;
    std::cout << std::endl;
    
    // ========================================================================
    // 步骤 2: 输出文件信息
    // ========================================================================
    
    demuxer.printFileInfo();
    
    // ========================================================================
    // 步骤 3: 输出流信息
    // ========================================================================
    
    demuxer.printStreamInfo();
    
    // ========================================================================
    // 步骤 4: 输出元数据
    // ========================================================================
    
    demuxer.printMetadata();
    
    // ========================================================================
    // 步骤 5: 演示数据包读取
    // ========================================================================
    
    demonstratePacketReading(demuxer, 20);
    
    // ========================================================================
    // 步骤 6: 关闭文件
    // ========================================================================
    
    demuxer.close();
    
    printSeparator("模块 2 完成");
    std::cout << std::endl;
    std::cout << "✅ 恭喜！你已经学会了媒体文件解封装。" << std::endl;
    std::cout << std::endl;
    std::cout << "📚 关键概念回顾：" << std::endl;
    std::cout << "  1. 容器格式（Container）: 媒体文件的封装格式（如 MP4、AVI）" << std::endl;
    std::cout << "  2. 流（Stream）: 容器中的音频、视频或字幕轨道" << std::endl;
    std::cout << "  3. 数据包（Packet）: 压缩的音视频数据单元" << std::endl;
    std::cout << "  4. 时间戳（PTS/DTS）: 用于音视频同步的时间信息" << std::endl;
    std::cout << "  5. 时间基（Time Base）: 时间戳的单位（分数形式）" << std::endl;
    std::cout << std::endl;
    std::cout << "📚 下一步：学习模块 3 - 音频解码" << std::endl;
    std::cout << std::endl;
    
    return 0;
}
