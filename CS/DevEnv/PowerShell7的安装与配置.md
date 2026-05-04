---
适用运行平台:
  - Windows
开发环境分类:
  - 基础编译器
---


创建日期: 2026-03-28


>安装PowerShell7的主要原因是
>1. 实现在windows系统中，在不改变语言编码为UTF-8的情况下实现控制台安装UTF-8的编码输入输出字符。
>2. 这样代码文件都可以用UTF-8的编码格式保存，并且在控制台正常输入输出中文字符。
### 1. 参考资源

#### 1. 1参考笔记

[安装和卸载PowerShell 7最新版详细教程-CSDN博客](https://blog.csdn.net/weixin_51032745/article/details/155480177)

#### 1.2参考视频

#### 1.3资源链接

### 2.配置流程

#### 2.1安装与卸载PowerShell

1. **先查看有哪些可用的PowerShell版本**：
	```shell
	winget search --id Microsoft.PowerShell
	```
	执行完毕后可以看到目前所有可以用的PowerShell的版本
2.  **安装PowerShell**：
	```shell
	winget install --id Microsoft.PowerShell --source winget
	```
3. **验证安装**：
	
	```shell
	pwsh --version
	```

	```shell
	$PSVersionTable.PSVersion
	```
	
	```shell
	$host
	```
4. **卸载PowerShell**：
	1. 卸载稳定版本
		```shell
		winget uninstall --id Microsoft.PowerShell
		```
	2. 如果PowerShell 安装为 .NET 全局工具，请运行以下命令：
		```shell
		dotnet tool uninstall --global PowerShell
		```
	3. 卸载预览版本
		```shell
		winget uninstall --id Microsoft.PowerShell.Preview
		```
5.  **验证是否卸载成功**
	```shell
	pwsh --version
	```
6. **更新PowerShell**
	1. 查看所有软件的可更新版本
		```shell
		winget upgrade
		```
	2. 也可精确查找PowerShell的可更新版本
		```shell
		winget upgrade --id Microsoft.PowerShell --exact
		```
	3. 更新PowerShell
		```
		winget upgrade --id Microsoft.PowerShell
		```

#### 2.2 配置PowerShell默认编码格式为UTF-8

##### 2.2.1将PowerShell设置为默认命令工具
- **方法一**：
	1. 先查找PowerShell7的安装路径：(该命令使用cmd执行)
		```shell
		where /R C:\ pwsh.exe
		```
	2. 到终端中设置默认启动项，将默认启动配置的PowerShell的**命令行**替换为查找的路径
- **方法二**：
	1. win + s 搜索PowerShell
	2. 打开**终端**，会发现多了一个PowerShel7的配置文件，将其设置为默认配置

>推荐使用方法二



##### 2.2.2将PowerShell设置为UTF-8

- **操作步骤**
	- 执行命令：
		```shell
		notepad $PROFILE
		```
		如果提示文件不存在，会问你是否新建，选择“是”。
	-  如果没有该文件，报错了则手动创建目录
		```shell
		New-Item -ItemType Directory -Path (Split-Path $PROFILE) -Force
		```
	- 并创建文件
		```shell
		if (-Not (Test-Path $PROFILE)) {  
		New-Item -ItemType File -Path $PROFILE -Force  
		}
		```
	- 再次执行
		```shell
		notepad $PROFILE
		```
	-  此时会以记事本的方式打开该文件，在记事本中添加
		```json
		cmd /c "chcp 65001 >nul"
		$OutputEncoding = [Console]::OutputEncoding = [System.Text.Encoding]::UTF8
		$InputEncoding  = [Console]::InputEncoding  = $OutputEncoding
		```
		第一行代码可以让PowerShell启动时不会弹出其他的说明
	-  打开PowerShell输入
		```shell
		chcp
		```
		如果`Active code page: 65001`则配置完成
			

>**注意**：该方法只能让PowerShell启动时跑一个脚本，通过这个方式把字符编码格式更换到UTF-8，也就是说其本体默认还是GBK。、
>所以在某些情况下依然会有乱码情况：
>	~~例如：Clion设置为外部终端运行，依然乱码，因为这个脚本都没跑起来同时也不建议这样操作。因为外部终端运行程序会跑的特别快，看不懂测试情况~~
>	更新：此方法可以做到基本不会乱码，如果乱码只需要在程序开始和结束两个地方都加上`system("pause");`
>**总结**：最好在终端用命令的方式跑测试，这样是最稳妥的方式

### 3. CMD命令哈启用UTF-8

>鉴于此操作比较简单，就放到这里算了

- **操作步骤**
	- `win + R`输入`regedit`打开注册表编辑器
	- 定位到
		```
		HKEY_LOCAL_MACHINE\SOFTWARE\Microsoft\Command Processor
		```
	- 右键新建字符串值`autorun`，值设为：
		```
		chcp 65001 > nul
		```
	- 打开命令行输入
		```shell
		chcp
		```
		如果`Active code page: 65001`则配置完成
		

### 环境画像 

 **开发环境分类** 
 ```meta-bind 
 INPUT[multiSelect(option(基础编译器), option(构建工具), option(数据库), option(编辑器配置), option(包管理), option(脚本插件), option(版本控制), option(虚拟化)):开发环境分类]
 ``` 

 **适用运行平台**
 ```meta-bind
 INPUT[multiSelect(option(Windows), option(macOS), option(Linux), option(跨平台)):适用运行平台]
 ```
