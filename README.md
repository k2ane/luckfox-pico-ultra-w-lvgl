# Luckfox Pico Ultra / W LVGL模板

由官方的实例修改而来，默认显示示例为lv_widget_demo

    编译环境
    ubuntu_22.04_lts_x86_64
    lvgl_v8.3

## 效果

![demo](./assets/demo.gif)

## 如何使用?

### 克隆本项目

```bash
cd ~
git clone --recurse-submodules https://github.com/k2ane/luckfox-pico-ultra-w-lvgl.git
cd ./luckfox-pico-ultra-w-lvgl
```

### 安装依赖环境

```bash
sudo apt update
sudo apt-get install -y git ssh make gcc gcc-multilib g++-multilib module-assistant expect g++ gawk texinfo libssl-dev bison flex fakeroot cmake unzip gperf autoconf device-tree-compiler libncurses5-dev pkg-config bc python-is-python3 passwd openssl openssh-server openssh-client vim file cpio rsync curl
```

### 拉取SDK

```bash
cd ~
git clone https://gitee.com/LuckfoxTECH/luckfox-pico.git
```

### 设置构建工具链

获取工具链绝对路径

```bash
cd luckfox-pico
pwd
```

设置工具链变量

```bash
export LUCKFOX_SDK_PATH=<YOUR LUCKFOX_SDK PATH>
```

### 构建项目

进入项目目录

```bash
cd ~
cd luckfox-pico-ultra-w-lvgl
```

构建项目

```bash
make -B build
make --build build
```

### 在开发板上运行程序

使用adb push将文件传输到开发板中

```bash
adb push ./bin/luckfox_lvgl /root
```

赋予执行权限

```bash
cd /root
chmod a+x ./luckfox_lvgl
```

运行程序

```bash
./luckfox_lvgl
```

### 清理构建文件

```bash
rm -rf ./build
```
