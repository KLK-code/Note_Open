这是一份obsidian笔记
目前需要用到的插件有：
1. Advanced  Canvas
2. Advanced Tables
3. Calendar
4. Dataview
5. Excalidraw
6. Git
7. Kanban
8. Latex Suite
9. Meta Bind
10. Mind Map
11. Notebook Navigator
12. PDF++
13. Style Settings
14. Tasks
15. VSCode Editor

vscode 配置

1. code runner 配置
   1. mac版本
        1. 生成的C可执行文件的路径配置
         ```
         "c": "cd \"$dir\" && mkdir -p \"$workspaceRoot/build\" && clang \"$fileName\" -g -fcolor-diagnostics -fansi-escape-codes -o \"$workspaceRoot/build/$fileNameWithoutExt\" && \"$workspaceRoot/build/$fileNameWithoutExt\""
         ```
        2. 生成的C++可执行文件的路径配置
        ```
        "cpp": "cd \"$dir\" && mkdir -p \"$workspaceRoot/build\" && clang++ \"$fileName\" -g -std=c++17 -fcolor-diagnostics -fansi-escape-codes -o \"$workspaceRoot/build/$fileNameWithoutExt\" && \"$workspaceRoot/build/$fileNameWithoutExt\""
        ```
   2. win版本
        1. 生成的C可执行文件的路径配置
            ```
            "c": "cd $dir && gcc $fileName -fexec-charset=GBK -o $workspaceRoot\\build_exes\\$fileNameWithoutExt.exe && $workspaceRoot\\build_exes\\$fileNameWithoutExt.exe",
            ```
        2. 生成的C++可执行文件的路径配置
            ```
            "cpp": "cd $dir && g++ $fileName -fexec-charset=GBK -o $workspaceRoot\\build_exes\\$fileNameWithoutExt.exe && $workspaceRoot\\build_exes\\$fileNameWithoutExt.exe",
            ```


2. tasks 中生成的可执行文件路径配置
    1. mac版本
        ```
        "args": [
            "-fdiagnostics-color=always",
            "-g",
            "-std=c++17", // Mac 建议明确指定标准，刷题用 17 或 20 比较香
            "${file}", 
            // 注意：Mac 的通配符 *.cpp 在这里通常能直接生效
            "${workspaceFolder}/utils/*.cpp", 
            "-I", "${workspaceFolder}",
            "-I", "${workspaceFolder}/utils", // 额外显式加上 utils 路径，防止找不到头文件
            "-o", "${workspaceFolder}/build_exes/${fileBasenameNoExtension}" 
            // Mac 的可执行文件没有 .exe 后缀！所以都放在build_exes里面也更方便gitignore
        ],
        ```
    2. win版本
        ```
        "args": [
            "-fdiagnostics-color=always",
            "-g", // -g下面的都是要编译的文件
            "${file}", // 当前文件，也就是main函数所在文件
            "${workspaceFolder}\\utils\\*.cpp", // 编译时会自动带上utils文件夹下所有的cpp文件，如果这个文件夹下面没有认识cpp文件会导致报错，可以手动新建一个dummy.cpp占位
            "-I", // -I下面的则是要include的头文件
            "${workspaceFolder}"\\utils, 
            // 如果只需要运行时生产的exe文件放在工作区的根目录下的build文件夹下面则只需要复制下面这一项
            "-o", // -o下面的则是要build生成exe文件 生成好后可以在终端中直接运行该exe
            "${workspaceFolder}\\build_exes\\${fileBasenameNoExtension}.exe"  
        ],
        ```
    win powershell的设置
        "PowerShell": {
            "source": "PowerShell",
            "icon": "terminal-powershell",
            "args": [
            "-NoExit",
            "-Command",
            "$OutputEncoding = [console]::InputEncoding = [console]::OutputEncoding = [System.Text.Encoding]::UTF8; chcp 65001 > $null"
            ]
        },

> **注意** 在vscode中一个工作区只能跑同一种类型文件