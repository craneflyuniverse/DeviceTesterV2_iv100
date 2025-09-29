## 快速开始

Step 1. 安装 RT-Thread Studio

1. 下载安装包: ([官网](https://www.rt-thread.org/download.html#download-rt-thread-studio))
2. 安装

Step 2. 获取代码

```bash
git clone git@github.com:chenmengxuan/DeviceTester.git
```

Step 3. 使用 RT-Thread Studio 加载工程

打开 RT-Thread Studio, 菜单: 文件 / 导入

- 选择根目录: 选择DeviceTester所在目录, DeviceTester/src
- 点击完成

Step 4. 编译

项目资源管理器窗口中, 选择该工程, 点击编译按钮, 也可以点击菜单: 项目 / 构建项目

Step 5. 烧录 

使用下载器(Jlink) 连接设备, 点击"下载程序"按钮

## 代码结构

```
|- applications/ 逻辑代码
|- cubemx/ 使用CubeMX生成的代码
|- drivers/ 当前驱动文件
|- libraries/ STM32的驱动文件
|- linkscripts/STM32F405VG/
|- packages
|- rt-thread/ # RT-Thread SDK
```
Step 5. 烧录 
