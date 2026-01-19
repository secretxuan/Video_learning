## 产品概述

一个面向C++初学者的FFmpeg音视频学习项目，通过循序渐进的模块化设计，从最基础的FFmpeg库使用开始，逐步实现音频解码播放和视频解码播放功能。项目不依赖任何图形库（如SDL2、Qt），专注于音视频处理的核心逻辑，使用命令行输出结果。每个学习模块独立可编译运行，配备极为详细的中文注释和原理说明文档。

## 核心功能

- **基础模块**：FFmpeg库初始化、版本信息获取、日志系统使用
- **解封装模块**：从音视频文件中读取封装格式、解析流信息、提取音视频数据包
- **解码模块**：音频解码（PCM数据）、视频解码（YUV帧数据）
- **音频播放器**：完整的音频文件解码流程，输出PCM数据到文件或命令行
- **视频播放器**：完整的视频文件解码流程，输出YUV帧信息到文件或命令行
- **文档系统**：每个模块配备原理说明文档、API使用指南、参数详解

## 技术栈

- **编程语言**：C++17
- **核心库**：FFmpeg 4.x/5.x（libavformat、libavcodec、libavutil、libswscale、libswresample）
- **构建工具**：CMake 3.15+
- **编译器**：GCC 7+ / Clang 10+ / MSVC 2019+
- **平台支持**：Linux、macOS、Windows

## 系统架构

### 整体架构模式

采用模块化分层架构，每个学习模块独立封装，按照学习难度递进组织：

```mermaid
graph TD
    A[基础模块 - FFmpeg初始化] --> B[解封装模块 - 容器格式解析]
    B --> C[音频解码模块]
    B --> D[视频解码模块]
    C --> E[音频播放器示例]
    D --> F[视频播放器示例]
    
    G[工具库 - 辅助函数] --> A
    G --> B
    G --> C
    G --> D
```

### 模块划分

#### 1. 基础模块（01_basics）

- **职责**：FFmpeg库初始化、环境配置、基础API使用
- **核心技术**：av_register_all()、avformat_version()、日志系统
- **依赖**：libavutil
- **接口**：独立可执行程序，命令行输出库版本和基础信息

#### 2. 解封装模块（02_demuxer）

- **职责**：打开媒体文件、读取封装格式、解析流信息、提取数据包
- **核心技术**：avformat_open_input()、avformat_find_stream_info()、av_read_frame()
- **依赖**：libavformat、libavcodec
- **接口**：
- `open_media_file(const char* filename)`: 打开媒体文件
- `print_stream_info()`: 输出流详细信息
- `extract_packets()`: 提取音视频数据包

#### 3. 音频解码模块（03_audio_decoder）

- **职责**：音频流解码、PCM数据输出、重采样处理
- **核心技术**：avcodec_find_decoder()、avcodec_decode_audio4()、swr_convert()
- **依赖**：libavcodec、libswresample
- **接口**：
- `decode_audio_packet()`: 解码单个音频包
- `save_pcm_data()`: 保存PCM数据到文件
- `print_audio_frame_info()`: 输出音频帧信息

#### 4. 视频解码模块（04_video_decoder）

- **职责**：视频流解码、YUV帧数据输出、图像格式转换
- **核心技术**：avcodec_find_decoder()、avcodec_decode_video2()、sws_scale()
- **依赖**：libavcodec、libswscale
- **接口**：
- `decode_video_packet()`: 解码单个视频包
- `save_yuv_frame()`: 保存YUV帧到文件
- `print_video_frame_info()`: 输出视频帧信息

#### 5. 音频播放器（05_audio_player）

- **职责**：完整的音频文件播放流程示例
- **核心技术**：整合解封装+音频解码
- **依赖**：所有前置模块
- **接口**：独立可执行程序，输入音频文件路径，输出播放进度和PCM数据

#### 6. 视频播放器（06_video_player）

- **职责**：完整的视频文件播放流程示例
- **核心技术**：整合解封装+视频解码
- **依赖**：所有前置模块
- **接口**：独立可执行程序，输入视频文件路径，输出播放进度和帧信息

#### 7. 工具库（utils）

- **职责**：通用辅助函数、错误处理、日志输出
- **核心技术**：av_strerror()、时间转换、内存管理
- **依赖**：libavutil
- **接口**：
- `check_ffmpeg_error()`: 错误码检查和输出
- `timestamp_to_string()`: 时间戳格式化
- `safe_free()`: 安全的内存释放

### 数据流

```mermaid
flowchart LR
    File[媒体文件] --> Demux[解封装器]
    Demux --> AudioPacket[音频数据包]
    Demux --> VideoPacket[视频数据包]
    
    AudioPacket --> AudioDecoder[音频解码器]
    AudioDecoder --> PCM[PCM原始数据]
    PCM --> AudioOutput[输出到文件/命令行]
    
    VideoPacket --> VideoDecoder[视频解码器]
    VideoDecoder --> YUV[YUV帧数据]
    YUV --> VideoOutput[输出到文件/命令行]
```

### 核心目录结构

```
cpp-ffmpeg-audio-video-learning/
├── CMakeLists.txt                    # 根构建配置
├── README.md                         # 项目总览和快速开始
├── docs/                             # 详细文档目录
│   ├── 00_环境配置.md
│   ├── 01_FFmpeg基础原理.md
│   ├── 02_解封装原理详解.md
│   ├── 03_音频解码原理.md
│   ├── 04_视频解码原理.md
│   ├── API参考手册.md
│   └── 常见问题FAQ.md
├── include/                          # 公共头文件
│   ├── common.h                      # 通用宏定义和类型
│   └── utils.h                       # 工具函数声明
├── src/
│   ├── utils/                        # 工具库实现
│   │   ├── CMakeLists.txt
│   │   ├── error_handler.cpp         # 错误处理
│   │   └── logger.cpp                # 日志系统
│   ├── 01_basics/                    # 基础模块
│   │   ├── CMakeLists.txt
│   │   ├── main.cpp                  # 入口程序
│   │   └── README.md                 # 模块说明
│   ├── 02_demuxer/                   # 解封装模块
│   │   ├── CMakeLists.txt
│   │   ├── demuxer.h
│   │   ├── demuxer.cpp
│   │   ├── main.cpp
│   │   └── README.md
│   ├── 03_audio_decoder/             # 音频解码模块
│   │   ├── CMakeLists.txt
│   │   ├── audio_decoder.h
│   │   ├── audio_decoder.cpp
│   │   ├── main.cpp
│   │   └── README.md
│   ├── 04_video_decoder/             # 视频解码模块
│   │   ├── CMakeLists.txt
│   │   ├── video_decoder.h
│   │   ├── video_decoder.cpp
│   │   ├── main.cpp
│   │   └── README.md
│   ├── 05_audio_player/              # 音频播放器示例
│   │   ├── CMakeLists.txt
│   │   ├── audio_player.cpp
│   │   └── README.md
│   └── 06_video_player/              # 视频播放器示例
│       ├── CMakeLists.txt
│       ├── video_player.cpp
│       └── README.md
├── test_media/                       # 测试媒体文件目录
│   ├── sample_audio.mp3
│   └── sample_video.mp4
└── build/                            # 构建输出目录（自动生成）
```

### 关键代码结构

#### 通用错误处理（utils）

```cpp
// include/utils.h
namespace FFmpegUtils {
    // 检查FFmpeg API返回值并输出错误信息
    bool checkError(int ret, const char* context);
    
    // 将时间戳转换为可读字符串（HH:MM:SS.mmm格式）
    std::string timestampToString(int64_t pts, AVRational time_base);
    
    // 安全释放FFmpeg资源
    void safeFree(AVFormatContext** ctx);
    void safeFree(AVCodecContext** ctx);
    void safeFree(AVFrame** frame);
}
```

#### 解封装器核心接口（02_demuxer）

```cpp
class Demuxer {
public:
    // 打开媒体文件并解析流信息
    bool open(const char* filename);
    
    // 获取音频流索引
    int getAudioStreamIndex() const;
    
    // 获取视频流索引
    int getVideoStreamIndex() const;
    
    // 读取下一个数据包
    bool readPacket(AVPacket* packet);
    
    // 输出所有流的详细信息
    void printStreamInfo() const;
    
    // 释放资源
    void close();
    
private:
    AVFormatContext* format_ctx_;  // 封装格式上下文
    int audio_stream_idx_;         // 音频流索引
    int video_stream_idx_;         // 视频流索引
};
```

#### 音频解码器核心接口（03_audio_decoder）

```cpp
class AudioDecoder {
public:
    // 初始化解码器（根据编码格式ID）
    bool init(AVCodecID codec_id, AVCodecParameters* params);
    
    // 解码音频数据包，输出PCM帧
    bool decode(AVPacket* packet, AVFrame* frame);
    
    // 将AVFrame中的PCM数据保存到文件
    void savePCM(AVFrame* frame, FILE* output_file);
    
    // 输出音频帧的详细信息（采样率、声道、格式等）
    void printFrameInfo(AVFrame* frame) const;
    
    // 释放解码器资源
    void close();
    
private:
    AVCodecContext* codec_ctx_;    // 解码器上下文
    SwrContext* swr_ctx_;          // 重采样上下文（用于格式转换）
};
```

#### 视频解码器核心接口（04_video_decoder）

```cpp
class VideoDecoder {
public:
    // 初始化解码器
    bool init(AVCodecID codec_id, AVCodecParameters* params);
    
    // 解码视频数据包，输出YUV帧
    bool decode(AVPacket* packet, AVFrame* frame);
    
    // 将YUV帧保存到文件
    void saveYUV(AVFrame* frame, FILE* output_file);
    
    // 输出视频帧信息（分辨率、像素格式、帧类型等）
    void printFrameInfo(AVFrame* frame) const;
    
    // 释放解码器资源
    void close();
    
private:
    AVCodecContext* codec_ctx_;    // 解码器上下文
    SwsContext* sws_ctx_;          // 图像格式转换上下文
};
```

### 技术实现方案

#### 1. FFmpeg初始化流程（01_basics）

**问题**: 如何正确初始化FFmpeg库并获取版本信息
**解决方案**:

- 使用`av_register_all()`注册所有编解码器和封装格式（FFmpeg 4.0前）
- 使用`avformat_version()`、`avcodec_version()`获取版本号
- 配置日志级别`av_log_set_level(AV_LOG_DEBUG)`
**实现步骤**:

1. 包含必要头文件：`libavformat/avformat.h`、`libavutil/avutil.h`
2. 调用注册函数（旧版本兼容性）
3. 输出版本信息到命令行
4. 设置日志回调函数，输出调试信息
5. 编写CMakeLists.txt链接FFmpeg库

#### 2. 媒体文件解封装（02_demuxer）

**问题**: 如何从MP4/MP3等容器中提取音视频流
**解决方案**:

- 使用`avformat_open_input()`打开文件
- 使用`avformat_find_stream_info()`探测流信息
- 遍历`streams`数组，找到音频/视频流索引
- 使用`av_read_frame()`循环读取数据包
**实现步骤**:

1. 创建`AVFormatContext`指针
2. 打开输入文件并检查返回值
3. 查找流信息（可能需要读取部分数据）
4. 遍历流，根据`codec_type`分类（AVMEDIA_TYPE_AUDIO/VIDEO）
5. 输出流元数据（比特率、时长、编码格式）
6. 循环读包并根据`stream_index`分发

#### 3. 音频解码处理（03_audio_decoder）

**问题**: 如何将压缩音频（AAC/MP3）解码为PCM
**解决方案**:

- 根据`codec_id`查找解码器`avcodec_find_decoder()`
- 创建并配置`AVCodecContext`
- 使用`avcodec_send_packet()`和`avcodec_receive_frame()`解码
- 使用`SwrContext`重采样为目标格式（如S16）
**实现步骤**:

1. 从流参数创建解码器上下文
2. 打开解码器`avcodec_open2()`
3. 创建`AVFrame`接收解码数据
4. 发送压缩包并接收解码帧
5. 配置重采样上下文（输入/输出格式、采样率、声道）
6. 转换并写入PCM数据到文件

#### 4. 视频解码处理（04_video_decoder）

**问题**: 如何将压缩视频（H.264/H.265）解码为YUV
**解决方案**:

- 查找视频解码器
- 配置解码器参数（分辨率、像素格式）
- 解码后使用`SwsContext`转换像素格式（如YUV420P）
**实现步骤**:

1. 创建视频解码器上下文
2. 打开解码器
3. 发送视频包并接收解码帧
4. 创建格式转换上下文（如转为YUV420P）
5. 转换并保存YUV数据
6. 输出帧信息（PTS、帧类型I/P/B）

**潜在挑战与应对**:

- **内存泄漏**: 每个`AVFrame`/`AVPacket`必须调用`av_frame_free()`/`av_packet_unref()`
- **时间戳处理**: 需要正确转换PTS（Presentation Time Stamp）为实际时间
- **多线程**: 初期项目保持单线程，避免复杂性

### 集成点

#### FFmpeg库链接（CMake配置）

```
# 查找FFmpeg组件
find_package(PkgConfig REQUIRED)
pkg_check_modules(FFMPEG REQUIRED 
    libavformat 
    libavcodec 
    libavutil 
    libswscale 
    libswresample
)

# 链接到目标
target_include_directories(target PRIVATE ${FFMPEG_INCLUDE_DIRS})
target_link_libraries(target PRIVATE ${FFMPEG_LIBRARIES})
```

#### 数据格式规范

- **音频数据包**: AVPacket，包含压缩音频数据和PTS/DTS
- **视频数据包**: AVPacket，包含压缩视频帧和时间戳
- **解码后音频**: AVFrame，包含PCM样本数组
- **解码后视频**: AVFrame，包含YUV平面数据

#### 错误处理机制

- 所有FFmpeg API调用必须检查返回值（负数表示错误）
- 使用`av_strerror()`将错误码转换为可读字符串
- 在工具库中封装统一的错误检查函数

## 技术考量

### 性能优化

- **内存管理**: 使用对象池复用`AVFrame`和`AVPacket`，减少分配开销
- **I/O优化**: 使用`avio_alloc_context()`自定义I/O回调，支持内存读取
- **解码加速**: 后期可扩展硬件加速（VAAPI/DXVA2）

### 安全措施

- **输入验证**: 检查文件路径有效性，防止空指针访问
- **资源释放**: 使用RAII封装FFmpeg资源，确保异常安全
- **缓冲区溢出**: 严格检查数据大小，避免越界访问

### 可扩展性

- **模块化设计**: 每个学习模块可独立编译为库或可执行文件
- **接口抽象**: 定义统一的解码器接口，便于扩展新格式
- **配置化**: 后期可添加配置文件支持（JSON/INI）

### 开发工作流

- **环境配置**: 提供Docker镜像或脚本自动安装FFmpeg开发库
- **构建流程**: 使用CMake跨平台构建，支持Debug/Release模式
- **测试策略**: 每个模块提供示例媒体文件和预期输出，便于验证
- **文档生成**: 使用Doxygen生成API文档（后期扩展）