

### 项目结构设计

#### 单模块桌面应用
- **目录结构**
	```
	simple_app/
	├── CMakeLists.txt
	├── main.cpp
	├── mainwindow.h
	├── mainwindow.cpp
	├── mainwindow.ui
	├── resources/
	│   ├── app.qrc
	│   ├── icons/
	│   │   ├── app.png
	│   │   └── document.png
	│   └── styles/
	│       └── dark.qss
	├── translations/
	│   ├── app_zh_CN.ts
	│   └── app_en.ts
	└── build/           # 构建目录
	
	```

- **CMakeLists.txt:**
	```cmake
	cmake_minimum_required(VERSION 3.21)
	project(SimpleApp VERSION 1.0.0)
	
	set(CMAKE_CXX_STANDARD 17)
	set(CMAKE_CXX_STANDARD_REQUIRED ON)
	
	find_package(Qt6 REQUIRED COMPONENTS Core Widgets LinguistTools)
	
	# 启用自动化工具
	set(CMAKE_AUTOMOC ON)
	set(CMAKE_AUTOUIC ON) 
	set(CMAKE_AUTORCC ON)
	
	# 应用程序
	qt_add_executable(simple_app
	    main.cpp
	    mainwindow.h
	    mainwindow.cpp
	    mainwindow.ui
	    resources/app.qrc
	)
	
	# 翻译
	qt_add_translations(simple_app
	    TS_FILES
	        translations/app_zh_CN.ts
	        translations/app_en.ts
	    SOURCES .
	)
	
	target_link_libraries(simple_app PRIVATE Qt6::Core Qt6::Widgets)
	
	# 安装配置
	install(TARGETS simple_app
	    RUNTIME DESTINATION bin
	)

	```

#### 中型项目结构

- **目录结构**
	```
	目录结构
	medium_app/
	├── CMakeLists.txt                  # 根配置
	├── cmake/                          # CMake 模块
	│   ├── Findxxx.cmake
	│   └── AppConfig.cmake
	├── src/                            # 源代码
	│   ├── CMakeLists.txt
	│   ├── main.cpp
	│   ├── core/                       # 核心模块
	│   │   ├── CMakeLists.txt
	│   │   ├── application.h
	│   │   ├── application.cpp
	│   │   └── config.h
	│   ├── gui/                        # 界面模块
	│   │   ├── CMakeLists.txt
	│   │   ├── mainwindow.h
	│   │   ├── mainwindow.cpp
	│   │   └── mainwindow.ui
	│   └── utils/                      # 工具模块
	│       ├── CMakeLists.txt
	│       ├── fileutils.h
	│       └── fileutils.cpp
	├── resources/                      # 资源文件
	│   ├── CMakeLists.txt
	│   ├── app.qrc
	│   └── images/
	├── tests/                          # 测试代码
	│   ├── CMakeLists.txt
	│   ├── test_core.cpp
	│   └── test_utils.cpp
	├── docs/                           # 文档
	├── translations/                   # 翻译文件
	│   ├── app_zh_CN.ts
	│   └── app_en.ts
	└── build/                          # 构建目录
	
	```

- **CMakeLists.txt:**
	```cmake
	cmake_minimum_required(VERSION 3.21)
	project(SimpleApp VERSION 1.0.0)
	
	set(CMAKE_CXX_STANDARD 17)
	set(CMAKE_CXX_STANDARD_REQUIRED ON)
	
	find_package(Qt6 REQUIRED COMPONENTS Core Widgets LinguistTools)
	
	# 启用自动化工具
	set(CMAKE_AUTOMOC ON)
	set(CMAKE_AUTOUIC ON) 
	set(CMAKE_AUTORCC ON)
	
	# 应用程序
	qt_add_executable(simple_app
	    main.cpp
	    mainwindow.h
	    mainwindow.cpp
	    mainwindow.ui
	    resources/app.qrc
	)
	
	# 翻译
	qt_add_translations(simple_app
	    TS_FILES
	        translations/app_zh_CN.ts
	        translations/app_en.ts
	    SOURCES .
	)
	
	target_link_libraries(simple_app PRIVATE Qt6::Core Qt6::Widgets)
	
	# 安装配置
	install(TARGETS simple_app
	    RUNTIME DESTINATION bin
	)
	
	```
#### 大型项目结构
- **目录结构**
	```
	large_project/
	├── CMakeLists.txt                  # 根配置
	├── cmake/                          # 构建系统
	│   ├── modules/                    # CMake 模块
	│   │   ├── Qt6Utils.cmake
	│   │   ├── Testing.cmake
	│   │   └── Packaging.cmake
	│   ├── toolchains/                 # 工具链
	│   │   ├── gcc.cmake
	│   │   └── msvc.cmake
	│   └── presets/                    # 预设配置
	│       └── CMakePresets.json
	├── libs/                           # 库模块
	│   ├── core/                       # 核心库
	│   │   ├── CMakeLists.txt
	│   │   ├── include/
	│   │   ├── src/
	│   │   └── tests/
	│   ├── network/                    # 网络库
	│   ├── database/                   # 数据库库
	│   └── ui/                         # UI 组件库
	├── apps/                           # 应用程序
	│   ├── main_app/                   # 主应用
	│   ├── admin_tool/                 # 管理工具
	│   └── plugin_manager/             # 插件管理器
	├── plugins/                        # 插件系统
	│   ├── CMakeLists.txt
	│   ├── interfaces/
	│   ├── basic_plugin/
	│   └── advanced_plugin/
	├── tests/                          # 测试套件
	│   ├── unit/                       # 单元测试
	│   ├── integration/                # 集成测试
	│   └── performance/                # 性能测试
	├── resources/                      # 共享资源
	│   ├── themes/
	│   ├── icons/
	│   └── translations/
	├── docs/                           # 项目文档
	│   ├── api/
	│   ├── user/
	│   └── developer/
	├── scripts/                        # 构建脚本
	│   ├── build.sh
	│   ├── deploy.py
	│   └── test_runner.py
	├── packaging/                      # 打包配置
	│   ├── linux/
	│   ├── windows/
	│   └── macos/
	└── build/                          # 构建输出
	    ├── debug/
	    ├── release/
	    └── packages/

	```

- **CMakeLists.txt:**
	```cmake
	cmake_minimum_required(VERSION 3.21)

	project(LargeProject
	    VERSION 3.2.1
	    DESCRIPTION "Enterprise Qt Application Suite"
	    HOMEPAGE_URL "https://example.com"
	    LANGUAGES CXX C
	)
	
	# 项目选项
	option(BUILD_SHARED_LIBS "Build shared libraries" ON)
	option(BUILD_TESTING "Build test suite" ON)
	option(BUILD_BENCHMARKS "Build benchmarks" OFF)
	option(BUILD_PLUGINS "Build plugin system" ON)
	option(ENABLE_LTO "Link Time Optimization" ON)
	option(ENABLE_UNITY_BUILD "Unity build" OFF)
	
	# 构建类型检查
	if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
	    set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Build type" FORCE)
	endif()
	
	# 全局设置
	set(CMAKE_CXX_STANDARD 20)
	set(CMAKE_CXX_STANDARD_REQUIRED ON)
	set(CMAKE_CXX_EXTENSIONS OFF)
	
	# CMake 模块路径
	list(APPEND CMAKE_MODULE_PATH 
	    "${CMAKE_SOURCE_DIR}/cmake/modules"
	)
	
	# 包含工具模块
	include(Qt6Utils)
	include(CompilerSettings)
	include(OutputDirectories)
	
	# Qt 查找和设置
	find_package(Qt6 REQUIRED COMPONENTS
	    Core Widgets Network Sql Concurrent
	    Quick QuickControls2 Multimedia
	    LinguistTools
	)
	
	# 全局编译器设置
	setup_compiler_settings()
	
	# 设置输出目录
	setup_output_directories()
	
	# Qt 自动化工具
	setup_qt_automation()
	
	# 第三方依赖
	find_package(Threads REQUIRED)
	find_package(OpenSSL)
	
	# 子项目
	add_subdirectory(libs)
	add_subdirectory(apps)
	add_subdirectory(resources)
	
	if(BUILD_PLUGINS)
	    add_subdirectory(plugins)
	endif()
	
	if(BUILD_TESTING)
	    enable_testing()
	    add_subdirectory(tests)
	endif()
	
	# 安装和打包
	include(cmake/Install.cmake)
	include(cmake/Packaging.cmake)
	
	# 开发工具
	include(cmake/Development.cmake)

	```