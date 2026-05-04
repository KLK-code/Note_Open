---
适用运行平台:
  - Windows
  - macOS
开发环境分类:
  - 编辑器配置
---

创建日期: 2026-03-28

### 1. 参考资源

#### 1. 1参考笔记

- [[gcc和clang的配置]]
- [[CMake的配置]]
#### 1.2参考视频

- [【vscode+cmake实战系列】环境搭建与配置_哔哩哔哩_bilibili](https://www.bilibili.com/video/BV1iH4y157aq/)
- [VS Code 零基础教程 | 持续更新中_哔哩哔哩_bilibili](https://www.bilibili.com/video/BV1ty4y1S7mC/)
- [【教程】vscode优化体验篇（推荐设置 && 推荐插件）_哔哩哔哩_bilibili](https://www.bilibili.com/video/BV1Hd4y1o7CN/)

#### 1.3资源链接

- [VsCode官方下载链接](https://code.visualstudio.com/)

###  2. 注意事项

- 由于下载和安装都算简单所以就不赘述怎么操作了，具体可以参考视频
- 目前的笔记仓库有我的VsCode的配置文件，就目前而言，已经算够用了

### 3.一些插件和使用时的配置与建议

#### tasks的配置说明
```json
{
    "tasks": [
        {
            "type": "cppbuild",
            "label": "C/C++: g++.exe 生成活动文件",
            "command": "D:\\DevTools\\mingw\\mingw64\\bin\\g++.exe",
            "args": [
                "-fdiagnostics-color=always",
                // 自定义头文件对应的所有cpp文件
                "-g",
                "${file}",                    
                "${workspaceFolder}\\utils\\*.cpp", 
                // 自定义需要包含的头文件
                "-I", "${workspaceFolder}\\utils",
                // 自定义build生产可执行文件的目录
                "-o", "${workspaceFolder}\\build_exes\\${fileBasenameNoExtension}.exe"
            ],
            "options": {
                "cwd": "${fileDirname}"
            },
            "problemMatcher": [
                "$gcc"
            ],
            "group": {
                "kind": "build",
                "isDefault": true
            },
            "detail": "调试器生成的任务。"
        }
    ],
    "version": "2.0.0"
}
```

- `${file}`就是当前文件
- `${workspaceFolder}`当前就工作区的根目录
- `*.cpp`就是选中所有`.cpp`后缀的文件，`*.h`，`*.txt`同理就是选择所有该后缀名的文件
 - **建议**
	1. 项目目录不要出现中文路径，更不要出现空格，如果路径出现这两个可能会导致一些奇奇怪怪的bug


#### Code Runner的一些配置

>这个配置可以做到让所有c/cpp文件能够都自动放在build_exes文件夹中

- **步骤**：
	1. 点开设置
	2. 搜索Code-runner: Executor Map
	3. 点击在“settingsjson 中编辑”
	4. 将下面的配置复制到对应行
	5. **注意**：一定不要随便改变这个配置所在的相对行，也就是不能和其他配置互换位置

>配置代码如下：
-  **mac版本**
	1. 生成的C可执行文件的路径配置
	    ```json
	    "c": "cd \"$dir\" && mkdir -p \"$workspaceRoot/build\" && clang \"$fileName\" -g -fcolor-diagnostics -fansi-escape-codes -o \"$workspaceRoot/build/$fileNameWithoutExt\" && \"$workspaceRoot/build/$fileNameWithoutExt\"",
	    ```
	2. 生成的C++可执行文件的路径配置
	    ```json
	    "cpp": "cd \"$dir\" && mkdir -p \"$workspaceRoot/build\" && clang++ \"$fileName\" -g -std=c++17 -fcolor-diagnostics -fansi-escape-codes -o \"$workspaceRoot/build/$fileNameWithoutExt\" && \"$workspaceRoot/build/$fileNameWithoutExt\"",
	    ```
- **win版本**
	1. 生成的C可执行文件的路径配置
		```json
		"c": "cd $dir && gcc $fileName -fexec-charset=GBK -o $workspaceRoot\\build_exes\\$fileNameWithoutExt.exe && $workspaceRoot\\build_exes\\$fileNameWithoutExt.exe",
		```
	2. 生成的C++可执行文件的路径配置
		```json
		"cpp": "cd $dir && g++ $fileName -fexec-charset=GBK -o $workspaceRoot\\build_exes\\$fileNameWithoutExt.exe && $workspaceRoot\\build_exes\\$fileNameWithoutExt.exe",
		```

#### 工作区

>建议使用VsCode开发项目、刷题或者做笔记都使用工作区的模式

- **好处如下·**
	1. 首先，一个窗口可以安装工作区的配置文件同时打开多个工作区
	2. 每个工作区的tasks都是隔离的，也就实现了：在一个窗口内同时维护多种语言的代码，无需新建多个项目

#### 输出中文乱码问题

- **最推荐的做法**：参考[[PowerShell7的安装与配置]]把PowerShell配置好，然后把默认终端选择为PowerShell，同时将code runner设置为run in terminal	
- 操作步骤如下：
	1. 设置默认终端
		1. 打开设置，在设置搜索
			```json
			terminal integrated default profile
			```
		2. 这时可以看到下图，勾选PowerShell
			![[Pasted image 20260328195147.png]]
	2. 将code runner设置为run in terminal	
		1. 在设置中搜索
			```json
			code runner terminal
			```
		2. 这是看到下图，勾选上
			![[Pasted image 20260328195602.png]]

> 至此大工告成

### 使用VsCode开发cmake项目的一些问题

>[!Note] include 自定义头文件报错问题：
>
>- 这个问题实质上是插件问题，如果你安装了==C/C+ + Clang Command Adapter==，那么在使用cmake构建项目时，很有可能会出现**VsCode虚空报错的问题**
> 即：项目可以正常编译运行，但是VsCode一直说**找不你自定义的头文件**。
> 此时只需要**禁用掉该插件**就好了，用默认C/C++插件式够用的
> - 如果是不能通过编译运行的，那说明的cmake写的有问题，应该去学习cmake的使用方式





### 环境画像 

 **开发环境分类** 
 ```meta-bind 
 INPUT[multiSelect(option(基础编译器), option(构建工具), option(数据库), option(编辑器配置), option(包管理), option(脚本插件), option(版本控制), option(虚拟化)):开发环境分类]
 ``` 

 **适用运行平台**
 ```meta-bind
 INPUT[multiSelect(option(Windows), option(macOS), option(Linux), option(跨平台)):适用运行平台]
 ```

