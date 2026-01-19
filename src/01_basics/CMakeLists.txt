# ============================================================================
# 模块 1: FFmpeg 基础 - CMake 配置
# ============================================================================

# 创建可执行文件
add_executable(01_basics
    main.cpp
)

# 链接库
target_link_libraries(01_basics
    PRIVATE ffmpeg_utils      # 工具库
    PRIVATE ${FFMPEG_LIBRARIES}  # FFmpeg 库
)

# 设置包含目录
target_include_directories(01_basics
    PRIVATE ${PROJECT_SOURCE_DIR}/include
    PRIVATE ${FFMPEG_INCLUDE_DIRS}
)
