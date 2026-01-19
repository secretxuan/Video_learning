# ============================================================================
# 模块 4: 视频解码 - CMake 配置
# ============================================================================

add_executable(04_video_decoder
    video_decoder.cpp
    main.cpp
)

target_link_libraries(04_video_decoder
    PRIVATE ffmpeg_utils
    PRIVATE ${FFMPEG_LIBRARIES}
)

target_include_directories(04_video_decoder
    PRIVATE ${PROJECT_SOURCE_DIR}/include
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}
    PRIVATE ${FFMPEG_INCLUDE_DIRS}
)
