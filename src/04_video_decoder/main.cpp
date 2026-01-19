/**
 * ============================================================================
 * 模块 4: 视频解码
 * 运行: ./04_video_decoder video.mp4 [output.yuv]
 * 播放: ffplay -f rawvideo -pixel_format yuv420p -video_size 1920x1080 output.yuv
 * ============================================================================
 */

#include "common.h"
#include "utils.h"
#include "video_decoder.h"
#include "../02_demuxer/demuxer.h"

using namespace FFmpegLearning;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "用法: " << argv[0] << " <视频文件> [输出YUV文件]" << std::endl;
        return 1;
    }
    
    const char* input_file = argv[1];
    const char* output_file = (argc >= 3) ? argv[2] : "output.yuv";
    
    setFFmpegLogLevel(AV_LOG_ERROR);
    
    Demuxer demuxer;
    if (!demuxer.open(input_file)) return 1;
    
    if (demuxer.getVideoStreamIndex() < 0) {
        LOG_ERROR("无视频流");
        return 1;
    }
    
    VideoDecoder decoder;
    if (!decoder.init(demuxer.getVideoStream()->codecpar)) return 1;
    
    decoder.printDecoderInfo();
    
    FILE* yuv_file = fopen(output_file, "wb");
    if (!yuv_file) {
        LOG_ERROR("无法创建输出文件");
        return 1;
    }
    
    LOG_INFO("开始解码视频...");
    
    AVPacket* packet = av_packet_alloc();
    AVFrame* frame = av_frame_alloc();
    int frame_count = 0;
    
    while (demuxer.readPacket(packet)) {
        if (packet->stream_index != demuxer.getVideoStreamIndex()) {
            av_packet_unref(packet);
            continue;
        }
        
        while (decoder.decode(packet, frame)) {
            frame_count++;
            if (frame_count % 30 == 1) {
                std::cout << "解码第 " << frame_count << " 帧, ";
                decoder.printFrameInfo(frame);
            }
            decoder.saveYUVToFile(frame, yuv_file);
            av_frame_unref(frame);
        }
        av_packet_unref(packet);
    }
    
    while (decoder.decode(nullptr, frame)) {
        frame_count++;
        decoder.saveYUVToFile(frame, yuv_file);
        av_frame_unref(frame);
    }
    
    av_packet_free(&packet);
    av_frame_free(&frame);
    fclose(yuv_file);
    
    printSeparator("解码完成");
    std::cout << "总帧数: " << frame_count << std::endl;
    std::cout << "输出: " << output_file << std::endl;
    std::cout << std::endl;
    
    return 0;
}
