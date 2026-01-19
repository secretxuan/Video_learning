add_executable(05_audio_player audio_player.cpp)
target_link_libraries(05_audio_player PRIVATE ffmpeg_utils ${FFMPEG_LIBRARIES})
target_include_directories(05_audio_player PRIVATE ${PROJECT_SOURCE_DIR}/include ${FFMPEG_INCLUDE_DIRS})
