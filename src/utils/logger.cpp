/**
 * ============================================================================
 * 文件: logger.cpp
 * 功能: 日志系统和调试输出函数实现
 * ============================================================================
 */

#include "utils.h"

namespace FFmpegLearning {

void setFFmpegLogLevel(int level) {
    // av_log_set_level: 设置 FFmpeg 内部日志输出级别
    // 参数说明：
    //   level: 日志级别（AV_LOG_QUIET, AV_LOG_ERROR, AV_LOG_INFO 等）
    // 
    // 作用：
    // - 控制 FFmpeg 内部函数输出的调试信息量
    // - 级别越高，输出的信息越少
    // - 建议调试时使用 AV_LOG_DEBUG，发布时使用 AV_LOG_ERROR
    av_log_set_level(level);
    
    // 输出当前日志级别（用于确认设置）
    const char* level_name;
    switch (level) {
        case AV_LOG_QUIET:   level_name = "QUIET (静默)"; break;
        case AV_LOG_PANIC:   level_name = "PANIC (严重错误)"; break;
        case AV_LOG_FATAL:   level_name = "FATAL (致命错误)"; break;
        case AV_LOG_ERROR:   level_name = "ERROR (错误)"; break;
        case AV_LOG_WARNING: level_name = "WARNING (警告)"; break;
        case AV_LOG_INFO:    level_name = "INFO (信息)"; break;
        case AV_LOG_VERBOSE: level_name = "VERBOSE (详细)"; break;
        case AV_LOG_DEBUG:   level_name = "DEBUG (调试)"; break;
        case AV_LOG_TRACE:   level_name = "TRACE (跟踪)"; break;
        default:             level_name = "UNKNOWN (未知)"; break;
    }
    
    std::cout << "[INFO] FFmpeg 日志级别设置为: " << level_name << std::endl;
}

void printSeparator(const char* title) {
    // 分隔线长度
    constexpr int separator_length = 80;
    
    if (title == nullptr || strlen(title) == 0) {
        // 如果没有标题，输出纯分隔线
        std::cout << std::string(separator_length, '=') << std::endl;
    } else {
        // 计算标题两侧的等号数量
        int title_len = strlen(title);
        int padding = (separator_length - title_len - 2) / 2;  // -2 是两侧的空格
        
        // 输出格式：====== 标题 ======
        std::cout << std::string(padding, '=') 
                  << " " << title << " "
                  << std::string(separator_length - padding - title_len - 2, '=')
                  << std::endl;
    }
}

} // namespace FFmpegLearning
