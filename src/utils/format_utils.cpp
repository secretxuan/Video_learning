/**
 * ============================================================================
 * 文件: format_utils.cpp
 * 功能: 媒体信息格式化和转换函数实现
 * ============================================================================
 */

#include "utils.h"
#include <sstream>
#include <iomanip>

namespace FFmpegLearning {

std::string getSampleFormatName(AVSampleFormat format) {
    // av_get_sample_fmt_name: 获取采样格式的名称字符串
    // 参数：采样格式枚举值
    // 返回：格式名称（C 字符串），如果格式未知则返回 nullptr
    const char* name = av_get_sample_fmt_name(format);
    
    if (name == nullptr) {
        return "unknown";
    }
    
    return std::string(name);
}

std::string getPixelFormatName(AVPixelFormat format) {
    // av_get_pix_fmt_name: 获取像素格式的名称字符串
    const char* name = av_get_pix_fmt_name(format);
    
    if (name == nullptr) {
        return "unknown";
    }
    
    return std::string(name);
}

std::string getCodecName(AVCodecID codec_id) {
    // avcodec_get_name: 根据编解码器 ID 获取名称
    // 参数：编解码器 ID（如 AV_CODEC_ID_H264）
    // 返回：编解码器名称（如 "h264"）
    // 
    // 常见编解码器 ID：
    // 视频：
    //   - AV_CODEC_ID_H264: H.264/AVC 编码
    //   - AV_CODEC_ID_H265/HEVC: H.265/HEVC 编码
    //   - AV_CODEC_ID_VP9: VP9 编码
    //   - AV_CODEC_ID_AV1: AV1 编码
    // 音频：
    //   - AV_CODEC_ID_AAC: AAC 编码
    //   - AV_CODEC_ID_MP3: MP3 编码
    //   - AV_CODEC_ID_OPUS: Opus 编码
    const char* name = avcodec_get_name(codec_id);
    
    if (name == nullptr) {
        return "unknown";
    }
    
    return std::string(name);
}

std::string formatFileSize(int64_t size_bytes) {
    // 将字节转换为易读的单位（B, KB, MB, GB）
    
    // 单位换算：
    // 1 KB = 1024 B
    // 1 MB = 1024 KB = 1048576 B
    // 1 GB = 1024 MB = 1073741824 B
    constexpr double KB = 1024.0;
    constexpr double MB = 1024.0 * 1024.0;
    constexpr double GB = 1024.0 * 1024.0 * 1024.0;
    
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);  // 保留 2 位小数
    
    if (size_bytes >= GB) {
        // 大于等于 1 GB
        oss << (size_bytes / GB) << " GB";
    } else if (size_bytes >= MB) {
        // 大于等于 1 MB
        oss << (size_bytes / MB) << " MB";
    } else if (size_bytes >= KB) {
        // 大于等于 1 KB
        oss << (size_bytes / KB) << " KB";
    } else {
        // 小于 1 KB
        oss << size_bytes << " B";
    }
    
    return oss.str();
}

std::string formatBitrate(int64_t bitrate) {
    // 将比特率转换为易读的单位（bps, kbps, Mbps）
    
    // 单位换算（比特率通常使用 1000 而不是 1024）：
    // 1 kbps = 1000 bps
    // 1 Mbps = 1000 kbps = 1000000 bps
    constexpr double KBPS = 1000.0;
    constexpr double MBPS = 1000.0 * 1000.0;
    
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2);
    
    if (bitrate >= MBPS) {
        // 大于等于 1 Mbps
        oss << (bitrate / MBPS) << " Mbps";
    } else if (bitrate >= KBPS) {
        // 大于等于 1 kbps
        oss << (bitrate / KBPS) << " kbps";
    } else {
        // 小于 1 kbps
        oss << bitrate << " bps";
    }
    
    return oss.str();
}

} // namespace FFmpegLearning
