# video_decode_ffmpeg

## 功能描述
完成使用ffmpeg解封装，并用lynxisdk进行视频解码的功能
输入格式：h264/h265编码格式的 裸流 封装流 网络流(rtsp rtmp http...)
输出格式： yuv数据 像素格式 nv12 nv21 yuv420p，默认输出nv12

## 示例测试

- [C++例程](./cpp)