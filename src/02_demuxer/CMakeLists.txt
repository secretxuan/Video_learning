# ============================================================================
# 模块 2: 媒体文件解封装 - CMake 配置
# ============================================================================

# 创建可执行文件
add_executable(02_demuxer
    demuxer.cpp
    main.cpp
)

# 链接库
target_link_libraries(02_demuxer
    PRIVATE ffmpeg_utils
    PRIVATE ${FFMPEG_LIBRARIES}
)

# 设置包含目录
target_include_directories(02_demuxer
    PRIVATE ${PROJECT_SOURCE_DIR}/include
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}
    PRIVATE ${FFMPEG_INCLUDE_DIRS}
)
