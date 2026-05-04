---
开发环境分类:
  - 构建工具
  - 包管理
适用运行平台:
  - macOS
  - Windows
---

创建日期: 2026-03-28

### 1. 参考资源

#### 1. 1参考笔记

#### 1.2参考视频
- [【vscode+cmake实战系列】环境搭建与配置_哔哩哔哩_bilibili](https://www.bilibili.com/video/BV1iH4y157aq/)

#### 1.3资源链接

- [CMake官网](https://cmake.org/download/)

###  2. 配置流程
#### win
1. 前往cmake官网[CMake官网](https://cmake.org/download/)下载 `cmake-<version>-windows-x86_64.zip`
2. 下载好后选一个专门放工具的文件夹解压，并找bin目录将其添加path
3. 添加path只需要打开设置找到**系统-系统信息-高级系统设置-环境变量-path**
4. 测试是否安装好，可输入`cmake --version`检查当前版本

#### mac

- 如果已经安装好了homebrew的话可以直接输入如下命令
	- 安装cmake：`brew install cmake`
	- 检查版本：`cmake --version`
	- 更新：`brew upgrade cmake`
	- 没安装建议参考[[Homebrew配置]]安装好

- 如果 Homebrew 没安装
	1. 打开官网下载页面：
	   - 访问 [CMake Download](https://cmake.org/download/)
	2. 选择对应系统的安装包：
	   - **macOS**：下载 `cmake-<version>-macos-universal.dmg` 或者 `.tar.gz`（官方推荐 dmg）
	   - **Windows**：下载 `cmake-<version>-windows-x86_64.msi`
	   - **Linux**：下载对应的二进制包或源码包（一般用 `.tar.gz`）
	3. 安装步骤（以 macOS dmg 为例）：
	   - 双击打开 `.dmg` 文件
	   - 拖动 CMake 图标到 `Applications` 文件夹
	   - 打开终端，添加命令行工具到 PATH（可选）：
		`sudo "/Applications/CMake.app/Contents/bin/cmake-gui" --install`
	   - 或者手动把 `/Applications/CMake.app/Contents/bin` 添加到 PATH：
	     `export PATH="/Applications/CMake.app/Contents/bin:$PATH"`
	4. 验证安装：
	   - 打开终端，输入：`cmake --version`
	   - 若输出类似于如下字段`cmake version 3.26.4`则安装成功


### 环境画像 

  **开发环境分类** 
 ```meta-bind 
 INPUT[multiSelect(option(基础编译器), option(构建工具), option(数据库), option(编辑器配置), option(包管理), option(脚本插件), option(版本控制), option(虚拟化)):开发环境分类]
 ``` 

 **适用运行平台**
 ```meta-bind
 INPUT[multiSelect(option(Windows), option(macOS), option(Linux), option(跨平台)):适用运行平台]
 ```
