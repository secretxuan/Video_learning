/**
 * ============================================================================
 * 文件: video_decoder.h
 * 功能: 视频解码器类声明
 * ============================================================================
 */

#ifndef FFMPEG_LEARNING_VIDEO_DECODER_H
#define FFMPEG_LEARNING_VIDEO_DECODER_H

#include "common.h"

namespace FFmpegLearning {

class VideoDecoder {
public:
    VideoDecoder();
    ~VideoDecoder();
    
    VideoDecoder(const VideoDecoder&) = delete;
    VideoDecoder& operator=(const VideoDecoder&) = delete;
    
    bool init(const AVCodecParameters* codecpar);
    void close();
    bool decode(AVPacket* packet, AVFrame* frame);
    bool saveYUVToFile(AVFrame* frame, FILE* output_file);
    void printDecoderInfo() const;
    void printFrameInfo(const AVFrame* frame) const;
    
private:
    bool initScaler();
    
private:
    const AVCodec* codec_;
    AVCodecContext* codec_ctx_;
    SwsContext* sws_ctx_;
    AVPixelFormat target_pix_fmt_;
};

} // namespace FFmpegLearning

#endif
