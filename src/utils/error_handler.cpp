/**
 * ============================================================================
 * 文件: error_handler.cpp
 * 功能: FFmpeg 错误处理函数实现
 * ============================================================================
 */

#include "utils.h"

namespace FFmpegLearning {

bool checkFFmpegError(int ret, const char* context) {
    // FFmpeg 函数返回值：
    // - 0 或正数：成功
    // - 负数：错误码（通常是 AVERROR(xxx) 宏定义的值）
    if (ret < 0) {
        // 创建错误信息缓冲区
        char errbuf[ERROR_BUFFER_SIZE];
        
        // av_strerror: 将 FFmpeg 错误码转换为可读的错误描述
        // 参数说明：
        //   ret: 错误码（负数）
        //   errbuf: 输出缓冲区
        //   sizeof(errbuf): 缓冲区大小
        av_strerror(ret, errbuf, sizeof(errbuf));
        
        // 输出错误信息到标准错误流
        // 格式：[ERROR] 上下文: 错误描述 (错误码: -数字)
        std::cerr << "[ERROR] " << context << ": " 
                  << errbuf << " (错误码: " << ret << ")" 
                  << std::endl;
        
        return false;  // 返回 false 表示有错误
    }
    
    return true;  // 返回 true 表示成功
}

std::string getFFmpegErrorString(int errnum) {
    // 错误码必须是负数
    if (errnum >= 0) {
        return "Success";  // 0 或正数表示成功
    }
    
    char errbuf[ERROR_BUFFER_SIZE];
    
    // 将错误码转换为字符串
    if (av_strerror(errnum, errbuf, sizeof(errbuf)) < 0) {
        // 如果转换失败，返回通用错误信息
        return "Unknown error (" + std::to_string(errnum) + ")";
    }
    
    return std::string(errbuf);
}

} // namespace FFmpegLearning
