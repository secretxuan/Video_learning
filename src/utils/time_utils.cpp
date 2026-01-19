/**
 * ============================================================================
 * 文件: time_utils.cpp
 * 功能: 时间戳转换和格式化函数实现
 * ============================================================================
 */

#include "utils.h"
#include <iomanip>  // std::setw, std::setfill
#include <sstream>  // std::ostringstream

namespace FFmpegLearning {

double timestampToSeconds(int64_t timestamp, AVRational time_base) {
    // FFmpeg 时间戳转换公式：
    // 秒 = timestamp × time_base.num / time_base.den
    // 
    // 解释：
    // - timestamp: 时间戳（整数）
    // - time_base: 时间基（分数），例如 {1, 90000} 表示 1/90000
    // - time_base.num: 分子（通常是 1）
    // - time_base.den: 分母（如 90000、48000 等）
    // 
    // 示例：
    //   timestamp = 90000, time_base = {1, 90000}
    //   秒 = 90000 × 1 / 90000 = 1.0 秒
    
    // 检查时间戳是否有效
    // AV_NOPTS_VALUE 表示时间戳未设置
    if (timestamp == AV_NOPTS_VALUE) {
        return 0.0;
    }
    
    // 使用 FFmpeg 提供的转换宏 av_q2d (AVRational to double)
    // av_q2d(time_base) 等价于 (double)time_base.num / time_base.den
    return timestamp * av_q2d(time_base);
}

std::string timestampToTimeString(int64_t timestamp, AVRational time_base) {
    // 先转换为秒数
    double seconds = timestampToSeconds(timestamp, time_base);
    
    // 再转换为时间字符串
    return secondsToTimeString(seconds);
}

std::string secondsToTimeString(double seconds) {
    // 时间格式：HH:MM:SS.mmm（时:分:秒.毫秒）
    
    // 计算时分秒
    int hours = static_cast<int>(seconds) / 3600;        // 小时
    int minutes = (static_cast<int>(seconds) % 3600) / 60;  // 分钟
    int secs = static_cast<int>(seconds) % 60;           // 秒
    int milliseconds = static_cast<int>((seconds - static_cast<int>(seconds)) * 1000);  // 毫秒
    
    // 使用 stringstream 格式化输出
    std::ostringstream oss;
    
    // 设置填充字符为 '0'，宽度为 2
    // std::setw(2) 表示至少占用 2 个字符位置
    // std::setfill('0') 表示不足 2 位时用 0 填充
    oss << std::setfill('0') 
        << std::setw(2) << hours << ":"       // 时（00-99）
        << std::setw(2) << minutes << ":"     // 分（00-59）
        << std::setw(2) << secs << "."        // 秒（00-59）
        << std::setw(3) << milliseconds;      // 毫秒（000-999）
    
    return oss.str();
}

} // namespace FFmpegLearning
