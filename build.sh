#!/bin/bash
# ============================================================================
# FFmpeg 学习项目 - 自动编译脚本
# ============================================================================

set -e  # 出错立即退出

echo "================================"
echo "FFmpeg 学习项目 - 编译脚本"
echo "================================"
echo ""

# 检查 FFmpeg 是否安装
if ! pkg-config --exists libavformat libavcodec libavutil libswscale libswresample; then
    echo "错误: 未找到 FFmpeg 开发库"
    echo "请先安装 FFmpeg："
    echo "  Ubuntu/Debian: sudo apt install libavformat-dev libavcodec-dev libavutil-dev libswscale-dev libswresample-dev"
    echo "  macOS: brew install ffmpeg"
    exit 1
fi

echo "✅ FFmpeg 版本: $(pkg-config --modversion libavformat)"
echo ""

# 创建并进入构建目录
if [ -d "build" ]; then
    echo "清理旧的构建目录..."
    rm -rf build
fi

mkdir build
cd build

echo "配置项目..."
cmake .. -DCMAKE_BUILD_TYPE=Release

echo ""
echo "编译项目..."
make -j$(nproc 2>/dev/null || echo 4)

echo ""
echo "================================"
echo "✅ 编译完成！"
echo "================================"
echo ""
echo "可执行文件位于: build/bin/"
echo ""
echo "运行示例："
echo "  ./bin/01_basics"
echo "  ./bin/02_demuxer <媒体文件>"
echo "  ./bin/03_audio_decoder <音频文件> [output.pcm]"
echo "  ./bin/04_video_decoder <视频文件> [output.yuv]"
echo "  ./bin/05_audio_player <音频文件>"
echo "  ./bin/06_video_player <视频文件>"
echo ""
