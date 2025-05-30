# C++示例

## 目录

- [C++示例](#c示例)
  - [目录](#目录)
  - [1. 程序编译](#1-程序编译)
    - [1.1 整体编译](#11-整体编译)
    - [1.2 单示例编译](#12-单示例编译)
  - [2. 运行](#2-运行)
  - [3. 测试结果](#3-测试结果)

## 1. 程序编译
### 1.1 整体编译
在LynAppZoo根目录下，执行
```bash
./build.sh
```
将对所有的示例进行编译，在bin目录生成可执行文件，生成的该示例可执行文件为`smi_sample`

### 1.2 单示例编译
在本sample的cpp目录中执行
```bash
mkdir build && cd build && cmake .. && make
```
在bin目录生成`smi_sample`可执行文件

## 2. 运行
在bin目录下运行
```bash
./smi_sample [OPTIONS]


OPTIONS:
  -h,     --help              Print this help message and exit 
  -d INT [0]                  lynxi device id. eg.:0 

cd bin/
./smi_sample -d 0


```

## 3. 测试结果
正确执行后，在控制台上会打印如下类似的信息。
```bash
driverVersion:1.21.0
chip 0 boardPowerDraw :14.068W
```