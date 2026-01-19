/**
 * ============================================================================
 * 文件: video_decoder.cpp
 * 功能: 视频解码器实现（包含详细注释）
 * ============================================================================
 */

#include "video_decoder.h"
#include "utils.h"

namespace FFmpegLearning {

VideoDecoder::VideoDecoder()
    : codec_(nullptr)
    , codec_ctx_(nullptr)
    , sws_ctx_(nullptr)
    , target_pix_fmt_(VIDEO_OUTPUT_FORMAT)
{
}

VideoDecoder::~VideoDecoder() {
    close();
}

bool VideoDecoder::init(const AVCodecParameters* codecpar) {
    if (codecpar == nullptr) {
        LOG_ERROR("编解码器参数为空");
        return false;
    }
    
    codec_ = avcodec_find_decoder(codecpar->codec_id);
    if (codec_ == nullptr) {
        LOG_ERROR("未找到解码器");
        return false;
    }
    
    codec_ctx_ = avcodec_alloc_context3(codec_);
    if (codec_ctx_ == nullptr) {
        LOG_ERROR("分配解码器上下文失败");
        return false;
    }
    
    int ret = avcodec_parameters_to_context(codec_ctx_, codecpar);
    if (!checkFFmpegError(ret, "复制参数失败")) {
        close();
        return false;
    }
    
    ret = avcodec_open2(codec_ctx_, codec_, nullptr);
    if (!checkFFmpegError(ret, "打开解码器失败")) {
        close();
        return false;
    }
    
    if (!initScaler()) {
        close();
        return false;
    }
    
    return true;
}

void VideoDecoder::close() {
    safeFree(&sws_ctx_);
    safeFree(&codec_ctx_);
    codec_ = nullptr;
}

bool VideoDecoder::decode(AVPacket* packet, AVFrame* frame) {
    if (codec_ctx_ == nullptr || frame == nullptr) {
        return false;
    }
    
    int ret = avcodec_send_packet(codec_ctx_, packet);
    if (ret < 0 && ret != AVERROR(EAGAIN) && ret != AVERROR_EOF) {
        checkFFmpegError(ret, "发送包失败");
        return false;
    }
    
    ret = avcodec_receive_frame(codec_ctx_, frame);
    if (ret == AVERROR(EAGAIN) || ret == AVERROR_EOF) {
        return false;
    }
    
    if (ret < 0) {
        checkFFmpegError(ret, "接收帧失败");
        return false;
    }
    
    return true;
}

bool VideoDecoder::saveYUVToFile(AVFrame* frame, FILE* output_file) {
    if (frame == nullptr || output_file == nullptr || sws_ctx_ == nullptr) {
        return false;
    }
    
    // 分配目标帧
    AVFrame* dst_frame = av_frame_alloc();
    dst_frame->format = target_pix_fmt_;
    dst_frame->width = codec_ctx_->width;
    dst_frame->height = codec_ctx_->height;
    
    av_frame_get_buffer(dst_frame, 0);
    
    // 格式转换
    sws_scale(sws_ctx_, frame->data, frame->linesize, 0, frame->height,
              dst_frame->data, dst_frame->linesize);
    
    // 写入 YUV 数据（Y、U、V 三个平面）
    int y_size = dst_frame->width * dst_frame->height;
    int u_size = y_size / 4;
    int v_size = y_size / 4;
    
    fwrite(dst_frame->data[0], 1, y_size, output_file);
    fwrite(dst_frame->data[1], 1, u_size, output_file);
    fwrite(dst_frame->data[2], 1, v_size, output_file);
    
    av_frame_free(&dst_frame);
    return true;
}

void VideoDecoder::printDecoderInfo() const {
    if (codec_ctx_ == nullptr) return;
    
    printSeparator("视频解码器信息");
    std::cout << "解码器: " << codec_->long_name << std::endl;
    std::cout << "分辨率: " << codec_ctx_->width << "x" << codec_ctx_->height << std::endl;
    std::cout << "像素格式: " << getPixelFormatName(codec_ctx_->pix_fmt) << std::endl;
    std::cout << std::endl;
}

void VideoDecoder::printFrameInfo(const AVFrame* frame) const {
    if (frame == nullptr) return;
    
    const char* frame_type = "未知";
    switch (frame->pict_type) {
        case AV_PICTURE_TYPE_I: frame_type = "I帧(关键帧)"; break;
        case AV_PICTURE_TYPE_P: frame_type = "P帧(预测帧)"; break;
        case AV_PICTURE_TYPE_B: frame_type = "B帧(双向帧)"; break;
    }
    
    std::cout << "帧类型: " << frame_type << ", "
              << "尺寸: " << frame->width << "x" << frame->height << std::endl;
}

bool VideoDecoder::initScaler() {
    sws_ctx_ = sws_getContext(
        codec_ctx_->width, codec_ctx_->height, codec_ctx_->pix_fmt,
        codec_ctx_->width, codec_ctx_->height, target_pix_fmt_,
        SWS_BILINEAR, nullptr, nullptr, nullptr
    );
    
    if (sws_ctx_ == nullptr) {
        LOG_ERROR("创建缩放上下文失败");
        return false;
    }
    
    return true;
}

} // namespace FFmpegLearning
