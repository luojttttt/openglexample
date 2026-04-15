# OpenGL 教学演示程序

## Why

需要一个交互式 OpenGL 演示程序，用于教学场景中逐步展示 OpenGL 渲染管线的关键概念。通过一个带效果选择列表的程序，学生可以直观地理解从点到三角形、顶点属性、深度测试等核心概念。

## What Changes

- 创建一个基于 C++ + GLFW + GLEW 的 OpenGL 演示程序
- 程序启动后显示一个效果选择菜单（通过键盘数字键切换）
- 实现 4 个教学演示效果：
  1. **三个点** - 展示最基础的图元 GL_POINTS
  2. **一个三角形** - 展示 GL_TRIANGLES 图元
  3. **顶点颜色插值** - 为三角形三个顶点赋予不同颜色，展示顶点属性和片段着色器的插值
  4. **深度测试** - 显示两个重叠三角形，演示深度值和 depth test 的效果

## Capabilities

### New Capabilities
- `gl-demo-runner`: OpenGL 窗口管理、着色器编译链接、渲染循环
- `effect-points`: 绘制三个点的演示效果
- `effect-triangle`: 绘制一个三角形的演示效果
- `effect-vertex-color`: 顶点颜色属性插值演示效果
- `effect-depth-test`: 深度测试演示效果

## Impact

- 新建 `src/main.cpp`: 程序入口、窗口创建、渲染循环、效果切换
- 新建 `src/shader.h` / `src/shader.cpp`: 着色器编译与链接工具类
- 新建 `src/effects.h` / `src/effects.cpp`: 各演示效果的实现
- 新建 `shaders/` 目录: 顶点着色器和片段着色器文件
- 新建 `CMakeLists.txt`: 构建配置
