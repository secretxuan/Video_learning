/**
 * ============================================================================
 * 模块 6: 完整视频播放器示例
 * 整合了解封装 + 视频解码的完整流程
 * ============================================================================
 */

#include "common.h"
#include "utils.h"

using namespace FFmpegLearning;

class SimpleVideoPlayer {
public:
    bool open(const char* filename) {
        if (avformat_open_input(&fmt_ctx_, filename, nullptr, nullptr) < 0) {
            return false;
        }
        avformat_find_stream_info(fmt_ctx_, nullptr);
        
        for (unsigned int i = 0; i < fmt_ctx_->nb_streams; i++) {
            if (fmt_ctx_->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_VIDEO) {
                video_stream_idx_ = i;
                break;
            }
        }
        
        if (video_stream_idx_ < 0) return false;
        
        AVCodecParameters* codecpar = fmt_ctx_->streams[video_stream_idx_]->codecpar;
        const AVCodec* codec = avcodec_find_decoder(codecpar->codec_id);
        codec_ctx_ = avcodec_alloc_context3(codec);
        avcodec_parameters_to_context(codec_ctx_, codecpar);
        avcodec_open2(codec_ctx_, codec, nullptr);
        
        return true;
    }
    
    void play() {
        AVPacket* pkt = av_packet_alloc();
        AVFrame* frame = av_frame_alloc();
        int frame_count = 0;
        
        printSeparator("开始播放");
        std::cout << "分辨率: " << codec_ctx_->width << "x" << codec_ctx_->height << std::endl;
        std::cout << std::endl;
        
        while (av_read_frame(fmt_ctx_, pkt) >= 0) {
            if (pkt->stream_index == video_stream_idx_) {
                if (avcodec_send_packet(codec_ctx_, pkt) == 0) {
                    while (avcodec_receive_frame(codec_ctx_, frame) == 0) {
                        frame_count++;
                        if (frame_count % 30 == 1) {
                            double pts = frame->pts * av_q2d(fmt_ctx_->streams[video_stream_idx_]->time_base);
                            const char* type = frame->pict_type == AV_PICTURE_TYPE_I ? "I" :
                                               frame->pict_type == AV_PICTURE_TYPE_P ? "P" : "B";
                            std::cout << "播放进度: " << secondsToTimeString(pts) 
                                      << " | 帧 #" << frame_count << " (" << type << ")" << std::endl;
                        }
                        av_frame_unref(frame);
                    }
                }
            }
            av_packet_unref(pkt);
        }
        
        av_packet_free(&pkt);
        av_frame_free(&frame);
        
        printSeparator("播放完成");
        std::cout << "总帧数: " << frame_count << std::endl;
    }
    
    ~SimpleVideoPlayer() {
        avcodec_free_context(&codec_ctx_);
        avformat_close_input(&fmt_ctx_);
    }
    
private:
    AVFormatContext* fmt_ctx_ = nullptr;
    AVCodecContext* codec_ctx_ = nullptr;
    int video_stream_idx_ = -1;
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "用法: " << argv[0] << " <视频文件>" << std::endl;
        return 1;
    }
    
    setFFmpegLogLevel(AV_LOG_ERROR);
    
    SimpleVideoPlayer player;
    if (player.open(argv[1])) {
        player.play();
    }
    
    return 0;
}
