/**
 * ============================================================================
 * 模块 5: 完整音频播放器示例
 * 整合了解封装 + 音频解码的完整流程
 * ============================================================================
 */

#include "common.h"
#include "utils.h"

using namespace FFmpegLearning;

class SimpleAudioPlayer {
public:
    bool open(const char* filename) {
        if (avformat_open_input(&fmt_ctx_, filename, nullptr, nullptr) < 0) {
            LOG_ERROR("打开文件失败");
            return false;
        }
        
        if (avformat_find_stream_info(fmt_ctx_, nullptr) < 0) {
            LOG_ERROR("查找流信息失败");
            return false;
        }
        
        for (unsigned int i = 0; i < fmt_ctx_->nb_streams; i++) {
            if (fmt_ctx_->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_AUDIO) {
                audio_stream_idx_ = i;
                break;
            }
        }
        
        if (audio_stream_idx_ < 0) {
            LOG_ERROR("未找到音频流");
            return false;
        }
        
        AVCodecParameters* codecpar = fmt_ctx_->streams[audio_stream_idx_]->codecpar;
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
        
        while (av_read_frame(fmt_ctx_, pkt) >= 0) {
            if (pkt->stream_index == audio_stream_idx_) {
                if (avcodec_send_packet(codec_ctx_, pkt) == 0) {
                    while (avcodec_receive_frame(codec_ctx_, frame) == 0) {
                        frame_count++;
                        if (frame_count % 50 == 1) {
                            double pts = frame->pts * av_q2d(fmt_ctx_->streams[audio_stream_idx_]->time_base);
                            std::cout << "播放进度: " << secondsToTimeString(pts) 
                                      << " | 帧 #" << frame_count << std::endl;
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
    
    ~SimpleAudioPlayer() {
        avcodec_free_context(&codec_ctx_);
        avformat_close_input(&fmt_ctx_);
    }
    
private:
    AVFormatContext* fmt_ctx_ = nullptr;
    AVCodecContext* codec_ctx_ = nullptr;
    int audio_stream_idx_ = -1;
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "用法: " << argv[0] << " <音频文件>" << std::endl;
        return 1;
    }
    
    setFFmpegLogLevel(AV_LOG_ERROR);
    
    SimpleAudioPlayer player;
    if (player.open(argv[1])) {
        player.play();
    }
    
    return 0;
}
