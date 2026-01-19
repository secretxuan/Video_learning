/**
 * ============================================================================
 * 模块 3: 音频解码
 * ============================================================================
 * 学习目标：
 * 1. 理解音频编解码的基本概念
 * 2. 学会使用 FFmpeg 解码音频
 * 3. 掌握音频重采样（格式转换）
 * 4. 了解 PCM 数据的存储和播放
 * 
 * 运行方式：
 *   ./03_audio_decoder <媒体文件路径> [输出文件路径]
 * 
 * 示例：
 *   ./03_audio_decoder music.mp3 output.pcm
 * 
 * 播放生成的 PCM 文件：
 *   ffplay -f s16le -ar 44100 -ac 2 output.pcm
 * ============================================================================
 */

#include "common.h"
#include "utils.h"
#include "audio_decoder.h"
#include "../02_demuxer/demuxer.h"

using namespace FFmpegLearning;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "用法: " << argv[0] << " <媒体文件> [输出PCM文件]" << std::endl;
        std::cout << std::endl;
        std::cout << "示例:" << std::endl;
        std::cout << "  " << argv[0] << " music.mp3 output.pcm" << std::endl;
        std::cout << std::endl;
        std::cout << "播放生成的 PCM 文件:" << std::endl;
        std::cout << "  ffplay -f s16le -ar 44100 -ac 2 output.pcm" << std::endl;
        return 1;
    }
    
    const char* input_file = argv[1];
    const char* output_file = (argc >= 3) ? argv[2] : "output.pcm";
    
    std::cout << std::endl;
    printSeparator("音频解码学习模块");
    std::cout << std::endl;
    
    setFFmpegLogLevel(AV_LOG_ERROR);
    
    // 打开媒体文件
    Demuxer demuxer;
    if (!demuxer.open(input_file)) {
        return 1;
    }
    
    // 检查是否有音频流
    if (demuxer.getAudioStreamIndex() < 0) {
        LOG_ERROR("文件中没有音频流");
        return 1;
    }
    
    // 初始化音频解码器
    AudioDecoder decoder;
    AVStream* audio_stream = demuxer.getAudioStream();
    
    if (!decoder.init(audio_stream->codecpar)) {
        return 1;
    }
    
    decoder.printDecoderInfo();
    
    // 打开输出文件
    FILE* pcm_file = fopen(output_file, "wb");
    if (pcm_file == nullptr) {
        LOG_ERROR("无法创建输出文件: %s", output_file);
        return 1;
    }
    
    LOG_INFO("开始解码音频...");
    LOG_INFO("输出文件: %s", output_file);
    std::cout << std::endl;
    
    // 分配 packet 和 frame
    AVPacket* packet = av_packet_alloc();
    AVFrame* frame = av_frame_alloc();
    
    int frame_count = 0;
    int packet_count = 0;
    
    // 读取并解码
    while (demuxer.readPacket(packet)) {
        // 只处理音频包
        if (packet->stream_index != demuxer.getAudioStreamIndex()) {
            av_packet_unref(packet);
            continue;
        }
        
        packet_count++;
        
        // 解码
        while (decoder.decode(packet, frame)) {
            frame_count++;
            
            // 每隔 100 帧输出一次信息
            if (frame_count % 100 == 1) {
                std::cout << "解码进度: " << frame_count << " 帧" << std::endl;
                decoder.printFrameInfo(frame);
            }
            
            // 保存 PCM 数据
            decoder.savePCMToFile(frame, pcm_file);
            
            av_frame_unref(frame);
        }
        
        av_packet_unref(packet);
    }
    
    // 刷新解码器
    LOG_INFO("刷新解码器...");
    while (decoder.decode(nullptr, frame)) {
        frame_count++;
        decoder.savePCMToFile(frame, pcm_file);
        av_frame_unref(frame);
    }
    
    // 清理资源
    av_packet_free(&packet);
    av_frame_free(&frame);
    fclose(pcm_file);
    
    printSeparator("解码完成");
    std::cout << "总数据包数: " << packet_count << std::endl;
    std::cout << "总帧数: " << frame_count << std::endl;
    std::cout << "输出文件: " << output_file << std::endl;
    std::cout << std::endl;
    std::cout << "播放命令: ffplay -f s16le -ar 44100 -ac 2 " << output_file << std::endl;
    std::cout << std::endl;
    
    return 0;
}
