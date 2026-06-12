# TypeTrace

TypeTrace 是一个用于将 TrueType 字体转换为 CNC 加工用 G-Code 或 DXF 格式的工具。

## 项目概述

该项目提供了两种版本：

- **命令行版本**：适合集成到脚本或自动化流程中
- **图形界面版本（Qt）**：提供直观的可视化操作界面

## 功能特性

- ✅ 支持加载系统中的 TrueType 字体
- ✅ 将文本转换为 G-Code 格式（适用于 CNC 铣床/雕刻机）
- ✅ 将文本转换为 DXF 格式（适用于 CAD 软件）
- ✅ 实时预览字体轮廓
- ✅ 可配置加工参数：
  - 安全高度
  - 切割深度
  - 缩放比例
  - 进给率
- ✅ 支持导出到文件

## 技术栈

- **语言**：C++
- **图形界面**：Qt 6
- **字体解析**：FreeType 2
- **构建工具**：qmake / Makefile

## 目录结构

```
TypeTrace/
├── qt/                    # Qt 图形界面版本
│   ├── main.cpp           # 程序入口
│   ├── mainwindow.h/cpp   # 主窗口
│   ├── renderer.h/cpp     # 渲染器（字体解析与代码生成）
│   ├── TypeTrace.pro      # Qt 项目文件
│   ├── mainwindow.ui      # UI 设计文件
│   ├── resources.qrc      # 资源文件
│   └── release/           # 编译输出目录
├── main.c                 # 命令行版本入口
├── renderer.c/h           # 字体渲染核心逻辑
├── outliner.c/h           # 轮廓处理
├── ft_error.c/h           # FreeType 错误处理
└── Makefile               # 命令行版本 Makefile
```

## 编译与运行

### 图形界面版本（推荐）

```bash
cd qt
qmake TypeTrace.pro
mingw32-make -j4
./release/TypeTrace.exe
```

### 命令行版本

```bash
make
./truetype-tracer.exe "Hello World" output.ngc
```

## 使用说明

### 图形界面

1. 运行 `TypeTrace.exe`
2. 在文本输入框中输入要转换的文字（默认："Hello World"）
3. 从下拉菜单中选择字体（自动加载系统字体）
   - 点击浏览按钮手动选择字体文件
4. 调整加工参数：
   - **安全高度**：刀具移动时的安全高度（默认：0.1）
   - **切割深度**：雕刻深度（默认：0.01）
   - **缩放比例**：字体大小缩放（默认：0.0003）
   - **进给率**：加工速度（默认：10.0）
5. 选择输出格式（G-Code 或 DXF）
6. 实时预览字体轮廓和生成的代码
7. 点击 **Export** 导出文件

### 命令行

```bash
truetype-tracer [options] "text" output_file

Options:
  -f, --font <path>    指定字体文件路径
  -s, --scale <value>  缩放比例（默认: 1.0）
  -d, --depth <value>  切割深度（默认: 1.0）
  -z, --z-safe <value> 安全高度（默认: 5.0）
  -feed <value>        进给率（默认: 100.0）
```

## 依赖项

- Qt 6 (仅图形界面版本)
- FreeType 2
- MinGW 编译器（Windows）

## 许可证

GNU GPL v2

## 作者

Yuming Xu

***

**注意**：此工具生成的 G-Code/DXF 文件仅供参考，请在实际 CNC 加工前进行充分测试和验证。
