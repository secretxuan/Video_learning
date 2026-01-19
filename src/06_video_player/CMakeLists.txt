add_executable(06_video_player video_player.cpp)
target_link_libraries(06_video_player PRIVATE ffmpeg_utils ${FFMPEG_LIBRARIES})
target_include_directories(06_video_player PRIVATE ${PROJECT_SOURCE_DIR}/include ${FFMPEG_INCLUDE_DIRS})
