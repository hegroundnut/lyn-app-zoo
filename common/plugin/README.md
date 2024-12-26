# plugin说明

## 目录介绍

```bash
.
├── osd
├── postprocess
│   ├── yolox_post
... ...
└── README.md

```


| 目录                  |说明                 |
|---                    |---                  |
| osd                   |图像叠加插件           |
| postprocess           |常用的模型后处理插件，[详细介绍](./postprocess/README.md)           |

osd插件使用交叉编译方式生成，通过lynPluginRegister/lynPluginRunAsync等LynSDK接口进行加载和调用，该插件库运行在芯片操作系统上。关于LynSDK Plugin更多信息请参考《LynARMPlugin开发指南》。
