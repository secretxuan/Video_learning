# FFmpeg 核心概念详解

## 1. 封装格式（Container Format）

### 概念
封装格式是存储音视频数据的"容器"，就像压缩包一样，可以包含多个音视频流。

### 常见格式
- **MP4**：最常用，兼容性好
- **MKV**：支持字幕、多音轨
- **AVI**：较老格式
- **FLV**：Flash 视频
- **TS**：传输流，用于直播

### FFmpeg 中的表示
```cpp
AVFormatContext* fmt_ctx;  // 封装格式上下文
fmt_ctx->iformat->name;    // 格式名称（如 "mov,mp4,m4a"）
```

---

## 2. 流（Stream）

### 概念
一个媒体文件可以包含多个流：
- 视频流（Video Stream）
- 音频流（Audio Stream）
- 字幕流（Subtitle Stream）

### 流索引
每个流有唯一的索引（stream_index），从 0 开始。

### FFmpeg 中的表示
```cpp
AVStream* stream = fmt_ctx->streams[stream_index];
stream->codecpar;          // 编解码器参数
stream->time_base;         // 时间基
stream->duration;          // 流时长
```

---

## 3. 编解码器（Codec）

### 编码器（Encoder）
将原始数据（PCM/YUV）压缩为编码数据（AAC/H.264）。

### 解码器（Decoder）
将编码数据解压为原始数据。

### 常见编解码器

**视频编解码器**：
- H.264（AVC）：最常用，兼容性好
- H.265（HEVC）：更高压缩率
- VP9：谷歌开发，WebM 使用
- AV1：新一代编解码器

**音频编解码器**：
- AAC：最常用
- MP3：经典格式
- Opus：高质量，低延迟
- FLAC：无损压缩

### FFmpeg 中的表示
```cpp
const AVCodec* codec = avcodec_find_decoder(AV_CODEC_ID_H264);
codec->name;               // "h264"
codec->long_name;          // "H.264 / AVC / MPEG-4 AVC"
```

---

## 4. 数据包（Packet）

### 概念
Packet 是压缩后的音视频数据单元，还未解码。

### 特点
- 体积小（压缩后）
- 无法直接播放
- 需要解码器处理

### FFmpeg 中的表示
```cpp
AVPacket* packet = av_packet_alloc();
packet->data;              // 压缩数据
packet->size;              // 数据大小
packet->stream_index;      // 所属流索引
packet->pts;               // 显示时间戳
packet->dts;               // 解码时间戳
packet->flags;             // 标志（如是否为关键帧）
```

---

## 5. 帧（Frame）

### 概念
Frame 是解码后的原始音视频数据，可以播放或处理。

### 音频帧
- PCM 数据：未压缩的音频样本
- 采样格式：S16、Float 等
- 声道：单声道、立体声等

### 视频帧
- YUV 数据：原始图像数据
- 帧类型：I 帧、P 帧、B 帧
- 分辨率：宽度 x 高度

### FFmpeg 中的表示
```cpp
AVFrame* frame = av_frame_alloc();

// 音频帧
frame->nb_samples;         // 样本数
frame->sample_rate;        // 采样率
frame->ch_layout;          // 声道布局
frame->data[0];            // 音频数据

// 视频帧
frame->width;              // 宽度
frame->height;             // 高度
frame->pict_type;          // 帧类型（I/P/B）
frame->data[0/1/2];        // YUV 三个平面
```

---

## 6. 时间戳（Timestamp）

### PTS（Presentation Time Stamp）
显示时间戳，表示这一帧应该在什么时间显示。

### DTS（Decode Time Stamp）
解码时间戳，表示这一帧应该在什么时间解码。

### 为什么有两个时间戳？
因为 B 帧的存在，解码顺序和显示顺序不同：
```
显示顺序：I0  P1  B2  B3  P4
解码顺序：I0  P1  P4  B2  B3
         DTS: 0   1   2   3   4
         PTS: 0   1   3   4   2
```

### 时间基（Time Base）
时间戳的单位，用分数表示。

**示例**：
```cpp
AVRational time_base = {1, 90000};  // 1/90000 秒
int64_t pts = 90000;                // 时间戳

// 转换为秒
double seconds = pts * av_q2d(time_base);  // 1.0 秒
```

---

## 7. 音频概念

### 采样率（Sample Rate）
每秒采样的次数，单位 Hz。

**常见采样率**：
- 44100 Hz：CD 音质
- 48000 Hz：专业音频
- 16000 Hz：语音通话

### 采样格式（Sample Format）
每个采样点的数据类型。

**常见格式**：
- **S16**：16 位有符号整数（最常用）
- **FLTP**：32 位浮点数（平面格式）
- **U8**：8 位无符号整数

**打包格式 vs 平面格式**：
- **打包（Packed）**：所有声道交错存储
  ```
  L0 R0 L1 R1 L2 R2 ...（立体声）
  ```
- **平面（Planar）**：每个声道独立存储
  ```
  Left:  L0 L1 L2 ...
  Right: R0 R1 R2 ...
  ```

### 声道布局（Channel Layout）
音频的声道配置。

**常见布局**：
- **单声道（Mono）**：1 个声道
- **立体声（Stereo）**：2 个声道（左、右）
- **5.1 环绕**：6 个声道

---

## 8. 视频概念

### 分辨率（Resolution）
图像的宽度和高度（像素数）。

**常见分辨率**：
- 1920x1080（1080p/Full HD）
- 1280x720（720p/HD）
- 3840x2160（4K/Ultra HD）

### 帧率（Frame Rate）
每秒显示的帧数，单位 fps。

**常见帧率**：
- 24 fps：电影
- 30 fps：普通视频
- 60 fps：高清视频

### 像素格式（Pixel Format）
像素的存储方式。

**YUV 格式**（最常用）：
- **YUV420P**：色度采样是亮度的 1/4
- **YUV422P**：色度采样是亮度的 1/2
- **YUV444P**：色度和亮度采样相同

**RGB 格式**：
- **RGB24**：每像素 3 字节（R、G、B）
- **RGBA**：每像素 4 字节（R、G、B、A）

### I/P/B 帧

**I 帧（Intra Frame）**：
- 关键帧，完整图像
- 独立解码，不依赖其他帧
- 体积最大

**P 帧（Predicted Frame）**：
- 预测帧，依赖前一帧
- 只存储差异数据
- 体积中等

**B 帧（Bi-directional Frame）**：
- 双向预测帧，依赖前后帧
- 压缩率最高
- 体积最小

**示例**：
```
I0  P1  P2  I3  P4  B5  B6  P7
↑   ↑   ↑   ↑   ↑   ↑↔  ↑↔  ↑
独立  ←  ←  独立  ←  ←→  ←→  ←
```

---

## 9. 重采样（Resample）

### 音频重采样
转换音频格式：
- 采样率转换：48000Hz → 44100Hz
- 采样格式转换：FLTP → S16
- 声道转换：立体声 → 单声道

### FFmpeg 中使用
```cpp
SwrContext* swr_ctx = swr_alloc();
swr_convert(swr_ctx, output_data, output_samples,
            input_data, input_samples);
```

---

## 10. 像素格式转换（Scale）

### 视频缩放和转换
- 像素格式转换：YUV420P → RGB24
- 图像缩放：1920x1080 → 1280x720
- 图像裁剪

### FFmpeg 中使用
```cpp
SwsContext* sws_ctx = sws_getContext(
    src_w, src_h, src_fmt,
    dst_w, dst_h, dst_fmt,
    SWS_BILINEAR, nullptr, nullptr, nullptr
);

sws_scale(sws_ctx, src_data, src_linesize, 0, src_h,
          dst_data, dst_linesize);
```

---

## 总结

这些核心概念是理解 FFmpeg 的基础。随着学习深入，你会对这些概念有更深刻的理解。

**建议**：
1. 先理解基本概念
2. 结合代码实践
3. 使用 ffprobe 分析实际文件
4. 逐步深入细节

**下一步**：开始动手编写代码，在实践中加深理解！
