# 模型后处理插件

## 目录

* [1. 程序编译](#1-程序编译)
    * [1.1 整体编译](#11-整体编译)
    * [1.2 指定插件编译](#12-指定插件编译)
    * [1.3 编译宏说明](#13-编译宏说明)
* [2. 使用](#2-使用)

## 1. 程序编译
### 1.1 整体编译
在common/plugin/postprocess目录下，执行
```bash
mkdir build && cd build && cmake .. <-DWITH_CROSS_COMPILE=ON>(可选) && make -j`nproc`
```
将对所有的模型后处理插件进行编译，在common/plugin/postprocess/lib目录生成插件库

### 1.2 指定插件编译
在指定插件目录中执行
```bash
mkdir build && cd build && cmake .. <-DWITH_CROSS_COMPILE=ON>(可选) && make -j`nproc`
```
在common/plugin/postprocess/lib目录生成指定插件

### 1.3 编译宏说明
`-DWITH_CROSS_COMPILE`宏定义指定是否通过交叉编译方式生成插件库，默认OFF使用非交叉编译方式，设置成ON时使用交叉编译方式。

## 2. 使用
使用非交叉编译方式生成的插件库，通过类似dlopen/dlsym等系统接口进行加载和调用，此时插件库运行在Host操作系统上。

使用交叉编译方式生成的插件库，通过lynPluginRegister/lynPluginRunAsync等LynSDK接口进行加载和调用，此时插件库运行在芯片操作系统上。关于LynSDK Plugin更多信息请参考《LynARMPlugin开发指南》。已预先交叉编译好插件库放在common/plugin/postprocess/cross_compiled_lib目录下。

当Host操作系统的CPU性能较弱(如嵌入式盒子)时，推荐采用交叉编译的插件库方式，可提高模型后处理的速度。同时也要注意两种方式需要正确进行加载和调用，否则程序无法正常执行。