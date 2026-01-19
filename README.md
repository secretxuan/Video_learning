# C++ FFmpeg 音视频学习项目

这是一个循序渐进的 C++ FFmpeg 音视频学习项目，从最基础的 FFmpeg 库使用开始，逐步实现音频播放器和视频播放器。每个模块独立可运行，配备极详细的中文注释。

## 🎯 项目特点

- **循序渐进**：从简单到复杂，10 个独立模块
- **极详细注释**：每行关键代码都有原理说明和参数解释
- **命令行输出**：专注音视频核心逻辑，不依赖图形库
- **跨平台支持**：CMake 配置，支持 Linux/macOS/Windows

## 📚 学习路径

### 模块 1: FFmpeg 基础（01_basics）
- FFmpeg 库初始化和版本信息
- 日志系统配置
- 工具函数使用

### 模块 2: 媒体文件解封装（02_demuxer）
- 打开媒体文件
- 读取流信息
- 提取音视频数据包

### 模块 3: 音频解码（03_audio_decoder）
- 音频解码器初始化
- PCM 数据输出
- 音频重采样

### 模块 4: 视频解码（04_video_decoder）
- 视频解码器初始化
- YUV 帧数据输出
- 像素格式转换

### 模块 5: 音频播放器（05_audio_player）
- 完整音频播放流程示例

### 模块 6: 视频播放器（06_video_player）
- 完整视频播放流程示例

## 🔧 环境要求

### 必需组件
- **CMake** 3.15+
- **C++ 编译器**：GCC 7+ / Clang 10+ / MSVC 2019+
- **FFmpeg** 4.x/5.x 开发库

### Ubuntu/Debian 安装
```bash
sudo apt update
sudo apt install build-essential cmake pkg-config
sudo apt install libavformat-dev libavcodec-dev libavutil-dev libswscale-dev libswresample-dev
```

### macOS 安装
```bash
brew install cmake ffmpeg pkg-config
```

### Windows 安装
1. 下载 [FFmpeg 开发包](https://ffmpeg.org/download.html)
2. 配置环境变量
3. 安装 Visual Studio 2019+ 或 MinGW

## 🚀 快速开始

### 1. 克隆/下载项目
```bash
cd /path/to/Video_learning
```

### 2. 编译项目
```bash
mkdir build && cd build
cmake ..
make -j4
```

### 3. 运行示例

#### 模块 1: 查看 FFmpeg 版本信息
```bash
./bin/01_basics
```

#### 模块 2: 解析媒体文件
```bash
./bin/02_demuxer /path/to/video.mp4
```

#### 模块 3: 解码音频
```bash
./bin/03_audio_decoder /path/to/music.mp3 output.pcm
# 播放 PCM 文件
ffplay -f s16le -ar 44100 -ac 2 output.pcm
```

#### 模块 4: 解码视频
```bash
./bin/04_video_decoder /path/to/video.mp4 output.yuv
# 播放 YUV 文件（替换为实际分辨率）
ffplay -f rawvideo -pixel_format yuv420p -video_size 1920x1080 output.yuv
```

#### 模块 5: 音频播放器
```bash
./bin/05_audio_player /path/to/music.mp3
```

#### 模块 6: 视频播放器
```bash
./bin/06_video_player /path/to/video.mp4
```

## 📖 学习建议

1. **按顺序学习**：从模块 1 开始，逐步推进
2. **阅读注释**：每个源文件都有详细的原理说明
3. **动手实践**：修改参数，观察输出变化
4. **参考文档**：docs 目录下有详细的原理讲解

## 📁 项目结构

```
Video_learning/
├── CMakeLists.txt          # 根构建配置
├── README.md               # 本文件
├── include/                # 公共头文件
│   ├── common.h            # 通用宏和类型定义
│   └── utils.h             # 工具函数声明
├── src/
│   ├── utils/              # 工具库实现
│   ├── 01_basics/          # 模块 1
│   ├── 02_demuxer/         # 模块 2
│   ├── 03_audio_decoder/   # 模块 3
│   ├── 04_video_decoder/   # 模块 4
│   ├── 05_audio_player/    # 模块 5
│   └── 06_video_player/    # 模块 6
└── build/                  # 编译输出目录
    └── bin/                # 可执行文件
```

## 🔍 核心概念

### 容器格式（Container）
媒体文件的封装格式，如 MP4、AVI、MKV，包含多个流。

### 流（Stream）
容器中的独立数据轨道，如视频流、音频流、字幕流。

### 数据包（Packet）
压缩的音视频数据单元，需要解码才能播放。

### 帧（Frame）
解码后的音视频数据，PCM 音频或 YUV 视频。

### 时间戳（PTS/DTS）
- **PTS**（Presentation Time Stamp）：显示时间
- **DTS**（Decode Time Stamp）：解码时间

### 时间基（Time Base）
时间戳的单位，分数形式（如 1/90000）。

## 🐛 常见问题

### Q: 编译时找不到 FFmpeg 库
A: 确保安装了 FFmpeg 开发包，并且 pkg-config 能找到它：
```bash
pkg-config --modversion libavformat
```

### Q: 运行时提示找不到 .so 文件
A: 设置 LD_LIBRARY_PATH：
```bash
export LD_LIBRARY_PATH=/usr/local/lib:$LD_LIBRARY_PATH
```

### Q: 如何调试 FFmpeg 内部日志
A: 在代码中设置日志级别：
```cpp
setFFmpegLogLevel(AV_LOG_DEBUG);
```

## 📚 扩展学习

- [FFmpeg 官方文档](https://ffmpeg.org/documentation.html)
- [FFmpeg Wiki](https://trac.ffmpeg.org/wiki)
- [雷霄骅博客](https://blog.csdn.net/leixiaohua1020)（FFmpeg 学习资源）

## 🤝 贡献

欢迎提交 Issue 和 Pull Request！

## 📝 许可证

本项目仅用于学习目的。FFmpeg 使用 LGPL/GPL 许可证。

---

**祝你学习愉快！** 🎉
