/**
 * ============================================================================
 * 模块 1: FFmpeg 基础使用
 * ============================================================================
 * 学习目标：
 * 1. 了解如何初始化 FFmpeg 库
 * 2. 获取 FFmpeg 各组件的版本信息
 * 3. 配置 FFmpeg 日志系统
 * 4. 理解 FFmpeg 的基本概念和术语
 * 
 * 知识点：
 * - FFmpeg 库的组成（libavformat、libavcodec 等）
 * - 版本号的含义（major.minor.micro）
 * - 日志级别的使用
 * ============================================================================
 */

#include "common.h"
#include "utils.h"

using namespace FFmpegLearning;

/**
 * 打印 FFmpeg 库的版本信息
 * 
 * FFmpeg 版本号格式：主版本.次版本.修订版本
 * 例如：5.1.2 表示：
 *   - 主版本 (major): 5 - 大版本升级，可能有不兼容的 API 变更
 *   - 次版本 (minor): 1 - 新功能添加，保持 API 兼容
 *   - 修订版本 (micro): 2 - Bug 修复，无 API 变更
 */
void printFFmpegVersions() {
    printSeparator("FFmpeg 版本信息");
    
    // 1. libavutil - 工具库
    // 提供：内存管理、数学运算、日志系统、像素格式定义等
    unsigned int avutil_version = avutil_version();
    std::cout << "libavutil 版本: " 
              << AV_VERSION_MAJOR(avutil_version) << "."
              << AV_VERSION_MINOR(avutil_version) << "."
              << AV_VERSION_MICRO(avutil_version)
              << std::endl;
    
    // 2. libavcodec - 编解码库
    // 提供：音视频编解码器、编解码器参数配置
    unsigned int avcodec_version = avcodec_version();
    std::cout << "libavcodec 版本: "
              << AV_VERSION_MAJOR(avcodec_version) << "."
              << AV_VERSION_MINOR(avcodec_version) << "."
              << AV_VERSION_MICRO(avcodec_version)
              << std::endl;
    
    // 3. libavformat - 封装格式库
    // 提供：媒体文件读写、流信息解析、容器格式支持
    unsigned int avformat_version = avformat_version();
    std::cout << "libavformat 版本: "
              << AV_VERSION_MAJOR(avformat_version) << "."
              << AV_VERSION_MINOR(avformat_version) << "."
              << AV_VERSION_MICRO(avformat_version)
              << std::endl;
    
    // 4. libswscale - 图像缩放库
    // 提供：图像缩放、像素格式转换（如 YUV 转 RGB）
    unsigned int swscale_version = swscale_version();
    std::cout << "libswscale 版本: "
              << AV_VERSION_MAJOR(swscale_version) << "."
              << AV_VERSION_MINOR(swscale_version) << "."
              << AV_VERSION_MICRO(swscale_version)
              << std::endl;
    
    // 5. libswresample - 音频重采样库
    // 提供：采样率转换、声道转换、音频格式转换
    unsigned int swresample_version = swresample_version();
    std::cout << "libswresample 版本: "
              << AV_VERSION_MAJOR(swresample_version) << "."
              << AV_VERSION_MINOR(swresample_version) << "."
              << AV_VERSION_MICRO(swresample_version)
              << std::endl;
    
    std::cout << std::endl;
}

/**
 * 打印 FFmpeg 配置信息
 * 
 * 配置信息包括：
 * - 编译时启用的功能（硬件加速、编解码器等）
 * - 许可证类型（LGPL / GPL）
 * - 编译器信息
 */
void printFFmpegConfiguration() {
    printSeparator("FFmpeg 编译配置");
    
    // avcodec_configuration() 返回编译配置字符串
    // 这个字符串很长，包含所有 --enable-xxx 和 --disable-xxx 选项
    const char* config = avcodec_configuration();
    std::cout << "编译配置选项：" << std::endl;
    std::cout << config << std::endl;
    std::cout << std::endl;
    
    // avcodec_license() 返回许可证信息
    // FFmpeg 有两种许可证：
    // - LGPL: 允许商业使用，但需要动态链接
    // - GPL: 开源项目使用，静态链接需要开源代码
    const char* license = avcodec_license();
    std::cout << "许可证类型: " << license << std::endl;
    std::cout << std::endl;
}

/**
 * 演示 FFmpeg 日志系统的使用
 * 
 * FFmpeg 内部会输出大量调试信息，通过日志级别可以控制输出量：
 * - 开发调试：使用 AV_LOG_DEBUG 或 AV_LOG_VERBOSE
 * - 正常运行：使用 AV_LOG_INFO
 * - 生产环境：使用 AV_LOG_ERROR 或 AV_LOG_WARNING
 */
void demonstrateLogLevels() {
    printSeparator("日志级别演示");
    
    std::cout << "日志级别说明：" << std::endl;
    std::cout << "  AV_LOG_QUIET   (静默): 不输出任何日志" << std::endl;
    std::cout << "  AV_LOG_PANIC   (-8):   严重错误（程序即将崩溃）" << std::endl;
    std::cout << "  AV_LOG_FATAL   (16):   致命错误（无法继续）" << std::endl;
    std::cout << "  AV_LOG_ERROR   (16):   错误信息" << std::endl;
    std::cout << "  AV_LOG_WARNING (24):   警告信息" << std::endl;
    std::cout << "  AV_LOG_INFO    (32):   一般信息（默认）" << std::endl;
    std::cout << "  AV_LOG_VERBOSE (40):   详细信息" << std::endl;
    std::cout << "  AV_LOG_DEBUG   (48):   调试信息" << std::endl;
    std::cout << "  AV_LOG_TRACE   (56):   跟踪信息（最详细）" << std::endl;
    std::cout << std::endl;
    
    // 设置为 INFO 级别（推荐用于学习）
    // 这样可以看到重要信息，但不会被过多调试信息淹没
    std::cout << "当前设置日志级别为: INFO" << std::endl;
    setFFmpegLogLevel(AV_LOG_INFO);
    std::cout << std::endl;
    
    // 你可以根据需要修改日志级别：
    // setFFmpegLogLevel(AV_LOG_DEBUG);    // 调试时使用
    // setFFmpegLogLevel(AV_LOG_ERROR);    // 只看错误信息
    // setFFmpegLogLevel(AV_LOG_QUIET);    // 完全静默
}

/**
 * 打印 FFmpeg 支持的格式和编解码器数量
 * 
 * FFmpeg 支持数百种格式和编解码器，这里统计一下数量
 */
void printSupportedFormatsInfo() {
    printSeparator("支持的格式统计");
    
    // 统计输入格式（封装格式，如 MP4、AVI、MKV）
    int input_format_count = 0;
    void* opaque = nullptr;
    const AVInputFormat* input_fmt = nullptr;
    
    // av_demuxer_iterate: 遍历所有输入格式（解封装器）
    // opaque 用于保存迭代状态，第一次调用传 nullptr
    while ((input_fmt = av_demuxer_iterate(&opaque))) {
        input_format_count++;
    }
    std::cout << "支持的输入格式数量: " << input_format_count << std::endl;
    
    // 统计输出格式
    int output_format_count = 0;
    opaque = nullptr;
    const AVOutputFormat* output_fmt = nullptr;
    
    // av_muxer_iterate: 遍历所有输出格式（封装器）
    while ((output_fmt = av_muxer_iterate(&opaque))) {
        output_format_count++;
    }
    std::cout << "支持的输出格式数量: " << output_format_count << std::endl;
    
    // 统计编解码器
    int codec_count = 0;
    opaque = nullptr;
    const AVCodec* codec = nullptr;
    
    // av_codec_iterate: 遍历所有编解码器
    while ((codec = av_codec_iterate(&opaque))) {
        codec_count++;
    }
    std::cout << "支持的编解码器数量: " << codec_count << std::endl;
    std::cout << std::endl;
}

/**
 * 演示一些常用的 FFmpeg 工具函数
 */
void demonstrateUtilityFunctions() {
    printSeparator("工具函数演示");
    
    // 1. 时间基转换示例
    std::cout << "【时间基转换示例】" << std::endl;
    AVRational time_base = {1, 90000};  // 1/90000 秒（常见于视频流）
    int64_t pts = 270000;  // 时间戳
    
    double seconds = timestampToSeconds(pts, time_base);
    std::string time_str = timestampToTimeString(pts, time_base);
    
    std::cout << "  时间基: " << time_base.num << "/" << time_base.den << std::endl;
    std::cout << "  时间戳: " << pts << std::endl;
    std::cout << "  转换结果: " << seconds << " 秒 (" << time_str << ")" << std::endl;
    std::cout << std::endl;
    
    // 2. 文件大小格式化示例
    std::cout << "【文件大小格式化示例】" << std::endl;
    int64_t file_size = 123456789;
    std::cout << "  原始大小: " << file_size << " 字节" << std::endl;
    std::cout << "  格式化: " << formatFileSize(file_size) << std::endl;
    std::cout << std::endl;
    
    // 3. 比特率格式化示例
    std::cout << "【比特率格式化示例】" << std::endl;
    int64_t bitrate = 5000000;  // 5 Mbps
    std::cout << "  原始比特率: " << bitrate << " bps" << std::endl;
    std::cout << "  格式化: " << formatBitrate(bitrate) << std::endl;
    std::cout << std::endl;
    
    // 4. 编解码器名称获取
    std::cout << "【常见编解码器名称】" << std::endl;
    std::cout << "  H.264: " << getCodecName(AV_CODEC_ID_H264) << std::endl;
    std::cout << "  H.265/HEVC: " << getCodecName(AV_CODEC_ID_HEVC) << std::endl;
    std::cout << "  AAC: " << getCodecName(AV_CODEC_ID_AAC) << std::endl;
    std::cout << "  MP3: " << getCodecName(AV_CODEC_ID_MP3) << std::endl;
    std::cout << std::endl;
    
    // 5. 像素格式名称
    std::cout << "【常见像素格式名称】" << std::endl;
    std::cout << "  YUV420P: " << getPixelFormatName(AV_PIX_FMT_YUV420P) << std::endl;
    std::cout << "  RGB24: " << getPixelFormatName(AV_PIX_FMT_RGB24) << std::endl;
    std::cout << "  NV12: " << getPixelFormatName(AV_PIX_FMT_NV12) << std::endl;
    std::cout << std::endl;
    
    // 6. 音频格式名称
    std::cout << "【常见音频采样格式名称】" << std::endl;
    std::cout << "  S16 (16位整数): " << getSampleFormatName(AV_SAMPLE_FMT_S16) << std::endl;
    std::cout << "  FLT (32位浮点): " << getSampleFormatName(AV_SAMPLE_FMT_FLT) << std::endl;
    std::cout << "  FLTP (平面浮点): " << getSampleFormatName(AV_SAMPLE_FMT_FLTP) << std::endl;
    std::cout << std::endl;
}

/**
 * 主函数
 */
int main(int argc, char* argv[]) {
    std::cout << std::endl;
    printSeparator("FFmpeg 基础学习模块");
    std::cout << std::endl;
    
    // 步骤 1: 打印版本信息
    printFFmpegVersions();
    
    // 步骤 2: 打印编译配置（可选，输出较长）
    // printFFmpegConfiguration();
    
    // 步骤 3: 演示日志系统
    demonstrateLogLevels();
    
    // 步骤 4: 打印支持的格式统计
    printSupportedFormatsInfo();
    
    // 步骤 5: 演示工具函数
    demonstrateUtilityFunctions();
    
    printSeparator("模块 1 完成");
    std::cout << std::endl;
    std::cout << "✅ 恭喜！你已经了解了 FFmpeg 的基础知识。" << std::endl;
    std::cout << "📚 下一步：学习模块 2 - 媒体文件解封装" << std::endl;
    std::cout << std::endl;
    
    return 0;
}
