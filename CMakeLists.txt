# ============================================================================
# CMake 配置文件 - C++ FFmpeg 音视频学习项目
# ============================================================================
# 用途：
# 1. 配置项目的编译器标准（C++17）
# 2. 查找并链接 FFmpeg 库
# 3. 管理所有子模块的构建
# ============================================================================

cmake_minimum_required(VERSION 3.15)

# 项目信息
project(FFmpegAudioVideoLearning 
    VERSION 1.0.0
    DESCRIPTION "循序渐进的FFmpeg音视频学习项目"
    LANGUAGES CXX
)

# ============================================================================
# 编译器配置
# ============================================================================

# 设置 C++ 标准为 C++17
# C++17 提供了更好的类型推导、结构化绑定等特性，使代码更简洁
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 设置编译输出目录
# 所有可执行文件输出到 build/bin 目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
# 所有静态库输出到 build/lib 目录
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# ============================================================================
# 查找 FFmpeg 库
# ============================================================================

# 使用 pkg-config 工具查找 FFmpeg 组件
# pkg-config 可以自动获取库的头文件路径和链接参数
find_package(PkgConfig REQUIRED)

# 查找 FFmpeg 的各个组件库：
# - libavformat: 封装格式处理（MP4、MP3、AVI等）
# - libavcodec:  编解码器（H.264、AAC、MP3等）
# - libavutil:   工具函数（内存管理、数学运算、日志等）
# - libswscale:  图像缩放和像素格式转换
# - libswresample: 音频重采样和格式转换
pkg_check_modules(FFMPEG REQUIRED 
    libavformat 
    libavcodec 
    libavutil 
    libswscale 
    libswresample
)

# 输出 FFmpeg 库的信息（用于调试）
message(STATUS "FFmpeg 库路径: ${FFMPEG_LIBRARY_DIRS}")
message(STATUS "FFmpeg 头文件路径: ${FFMPEG_INCLUDE_DIRS}")
message(STATUS "FFmpeg 版本: ${FFMPEG_VERSION}")

# ============================================================================
# 全局包含目录
# ============================================================================

# 添加项目的公共头文件目录
# 所有子模块都可以访问这个目录下的头文件
include_directories(${PROJECT_SOURCE_DIR}/include)

# 添加 FFmpeg 的头文件目录
include_directories(${FFMPEG_INCLUDE_DIRS})

# ============================================================================
# 添加子目录（按学习顺序）
# ============================================================================

# 工具库（所有模块的公共依赖）
add_subdirectory(src/utils)

# 模块 1: FFmpeg 基础使用
add_subdirectory(src/01_basics)

# 模块 2: 媒体文件解封装
add_subdirectory(src/02_demuxer)

# 模块 3: 音频解码
add_subdirectory(src/03_audio_decoder)

# 模块 4: 视频解码
add_subdirectory(src/04_video_decoder)

# 模块 5: 完整音频播放器示例
add_subdirectory(src/05_audio_player)

# 模块 6: 完整视频播放器示例
add_subdirectory(src/06_video_player)

# ============================================================================
# 编译选项
# ============================================================================

# Debug 模式下启用更多警告
if(CMAKE_BUILD_TYPE MATCHES Debug)
    if(MSVC)
        # Visual Studio 编译器警告选项
        add_compile_options(/W4)
    else()
        # GCC/Clang 编译器警告选项
        add_compile_options(-Wall -Wextra -pedantic)
    endif()
endif()

# ============================================================================
# 安装规则（可选）
# ============================================================================

# 安装所有可执行文件到系统目录
install(DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/
    DESTINATION bin
    USE_SOURCE_PERMISSIONS
)

# ============================================================================
# 打印构建信息
# ============================================================================

message(STATUS "==================================================")
message(STATUS "项目名称: ${PROJECT_NAME}")
message(STATUS "项目版本: ${PROJECT_VERSION}")
message(STATUS "构建类型: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ 标准: C++${CMAKE_CXX_STANDARD}")
message(STATUS "输出目录: ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")
message(STATUS "==================================================")
