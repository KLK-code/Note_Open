---
开发环境分类:
  - 基础编译器
适用运行平台:
  - macOS
  - Windows
  - Linux
---


创建日期: 2026-03-28


### 1. 参考资源

#### 1. 1参考笔记

#### 1.2参考视频

- [【vscode+cmake实战系列】环境搭建与配置_哔哩哔哩_bilibili](https://www.bilibili.com/video/BV1iH4y157aq/)

#### 1.3资源链接

- [mingw-w64](https://www.mingw-w64.org/downloads/) 
	此链接里面包含很多的下载途径，后续如果需要再mac或者ubuntu下载mingw-w64都可以通过根据这里的说明进行下载
	
### 2. 配置流程

#### win
1. mingw下载时选择的文件标准如下：
	1. x86_64(64位系统)，posix（支持跨平台接口），
	2. ucrt-rt_v11（至此C++11及以上版本）
	3. 同时 选择zip免安装版本安装
2. 下载好后选一个专门放工具的文件夹解压，并找bin目录将其添加path
3. 添加path只需要打开设置找到**系统-系统信息-高级系统设置-环境变量-path**

#### mac

1. 如果没安装homebrew，请参阅[[Homebrew配置]]，配置好homebrew
2. 安装gcc：
	```shell
	brew install gcc
	```
3. 检查是否已经安装完成：
	```shell
	ls /opt/homebrew/bin/
	```
	如果看打了gcc-15，g++-15等类似的字样则安装成功（版本号可能会更新）

#### linux

待更新....

###  环境画像

 **开发环境分类** 
 ```meta-bind 
 INPUT[multiSelect(option(基础编译器), option(构建工具), option(数据库), option(编辑器配置), option(包管理), option(脚本插件), option(版本控制), option(虚拟化)):开发环境分类]
 ``` 

 **适用运行平台**
 ```meta-bind
 INPUT[multiSelect(option(Windows), option(macOS), option(Linux), option(跨平台)):适用运行平台]
 ```
