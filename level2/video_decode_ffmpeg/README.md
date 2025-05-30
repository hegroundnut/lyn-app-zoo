# video_decode_ffmpeg

## 功能描述
完成使用ffmpeg解封装，并用lynxisdk进行视频解码的功能
输入格式：h264/h265编码格式的 裸流 封装流 
输出格式： yuv数据 像素格式 nv12 nv21 yuv420p，默认输出nv12(如需要更改格式，修改代码中m_vdecAttr.outputFmt参数)

## 模型列表
无

## 数据准备
1 下载`lynxi网盘`的data下video_decode_ffmpeg目录；
2 在工程根目录创建data目录，将下载的目录放到data目录下。

## 示例测试

- [C++例程](./cpp)