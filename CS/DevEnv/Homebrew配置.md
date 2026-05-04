---
适用运行平台:
  - macOS
开发环境分类:
  - 包管理
---

创建日期: 2026-03-28

### 1. 参考资源

#### 1. 1参考笔记

[MacBook使用笔记：安装Homebrew](https://zhuanlan.zhihu.com/p/372576355)

#### 1.2参考视频

#### 1.3资源链接

### 2.下载步骤

- 在有vpn且网络环境尚可的情况下可以在终端中使用这个命令如下
	```shell
	/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
	```
	
- 如果报错或者下载速度异常缓慢则需要用到国内镜像了，命令如下
	```shell
	/bin/zsh -c "$(curl -fsSL https://gitee.com/cunkai/HomebrewCN/raw/master/Homebrew.sh)"
	```
	
- 输入完命令后只需要按照说明选择镜像源

- 如果存在旧版本就输入“Y”，回车，选择删除旧版本

- 如果之前没有安装过git，会终止homebrew安装，弹出git安装提示，点击“安装”。

- 耐心等待git安装完成后，再次运行homebrew安装指令，重新根据提示操作即可。

- 通过在终端输入`brew -v`，可以查看homebrew版本，如果正确输出版本信息，表示成功安装。

>注意：安装过程中可能会需要排队和多次输入密码，**中途最好不要退出了**，否则都要重来一遍，没错，安装就是**非常缓慢**

如需卸载，使用指令：
```shell
/bin/zsh -c "$(curl -fsSL https://gitee.com/cunkai/HomebrewCN/raw/master/HomebrewUninstall.sh)"
```


### 环境画像 

 **开发环境分类** 
 ```meta-bind 
 INPUT[multiSelect(option(基础编译器), option(构建工具), option(数据库), option(编辑器配置), option(包管理), option(脚本插件), option(版本控制), option(虚拟化)):开发环境分类]
 ``` 

 **适用运行平台**
 ```meta-bind
 INPUT[multiSelect(option(Windows), option(macOS), option(Linux), option(跨平台)):适用运行平台]
 ```
