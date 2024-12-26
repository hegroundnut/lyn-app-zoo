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

将对所有的示例进行编译，在bin目录生成可执行文件，生成的该示例可执行文件为`fetchIpeData`

### 1.2 单示例编译

在本sample的cpp目录中执行

```bash
mkdir build && cd build && cmake .. && make
```

在lynappzoo/bin目录生成`fetchIpeData`可执行文件

## 2. 运行

在bin目录下运行

```bash
Usage: fetchIpeData [params] inputPath outputPath

        -?, -h, --help (value:true)
                print help information.
        -d, --device_id (value:0)
                lynxi device id
        -s, --saveType (value:1)
                0 not save; 1 save.

        inputPath
                input file path
        outputPath (value:../data/)
                output path.

cd bin/
./fetchIpeData -d=0 -s=1 ../data/out_3840x2160.yuv ../data
```

## 3. 测试结果

正确执行后，在控制台上会打印如下类似的信息。

```bash
 2024/04/24 15:29:31.662823 I [main.cpp:main:167] ipe sample begin
 2024/04/24 15:29:31.953745 I [main.cpp:main:214] set ipe parameter
 2024/04/24 15:29:31.977334 I [main.cpp:main:257] ipe process and save output finish
```
