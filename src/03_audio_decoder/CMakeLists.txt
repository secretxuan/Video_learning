# ============================================================================
# 模块 3: 音频解码 - CMake 配置
# ============================================================================

add_executable(03_audio_decoder
    audio_decoder.cpp
    main.cpp
)

target_link_libraries(03_audio_decoder
    PRIVATE ffmpeg_utils
    PRIVATE ${FFMPEG_LIBRARIES}
)

target_include_directories(03_audio_decoder
    PRIVATE ${PROJECT_SOURCE_DIR}/include
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}
    PRIVATE ${FFMPEG_INCLUDE_DIRS}
)
