# ============================================================================
# 工具库 CMake 配置
# ============================================================================
# 功能：编译工具库为静态库，供所有学习模块使用
# ============================================================================

# 创建静态库目标
# STATIC 表示编译为静态库（.a 或 .lib 文件）
add_library(ffmpeg_utils STATIC
    error_handler.cpp
    logger.cpp
    time_utils.cpp
    resource_manager.cpp
    format_utils.cpp
)

# 链接 FFmpeg 库
# 工具库需要使用 FFmpeg 的错误处理、日志等功能
target_link_libraries(ffmpeg_utils
    PRIVATE ${FFMPEG_LIBRARIES}
)

# 设置包含目录
# PUBLIC 表示使用此库的目标也会继承这些包含目录
target_include_directories(ffmpeg_utils
    PUBLIC ${PROJECT_SOURCE_DIR}/include
    PRIVATE ${FFMPEG_INCLUDE_DIRS}
)

# 编译选项
if(MSVC)
    # Windows: 启用多处理器编译
    target_compile_options(ffmpeg_utils PRIVATE /MP)
else()
    # Linux/macOS: 启用更多警告
    target_compile_options(ffmpeg_utils PRIVATE -Wall -Wextra)
endif()
