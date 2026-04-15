# OpenGL 教学演示程序 - 设计

## Context

这是一个从零开始的项目，目标是创建一个 OpenGL 教学演示程序。目标用户是学习 OpenGL 的学生，需要直观地看到不同渲染概念的效果。

## Goals / Non-Goals

**Goals:**
- 程序结构清晰，便于教学讲解
- 每个效果独立，代码可单独阅读理解
- 着色器代码内嵌在 C++ 源码中（避免文件路径问题，便于分发）
- 键盘数字键切换效果，操作简单

**Non-Goals:**
- 不需要复杂的 UI 框架
- 不需要纹理、光照等高级特性
- 不需要相机系统（使用固定视角）
- 不需要跨平台兼容性处理（Windows + MSVC 即可）

## Decisions

### Decision 1: 技术栈选择

使用 C++ + GLFW + GLEW + OpenGL 3.3 Core Profile。
- GLFW：轻量级窗口管理，API 简洁
- GLEW：成熟的 OpenGL 扩展加载库
- OpenGL 3.3 Core Profile：现代 OpenGL，教学价值高

### Decision 2: 着色器源码内嵌

将着色器源码以 C++ 字符串常量的形式内嵌在代码中，而非从文件读���。
- 优点：避免文件路径问题，单个可执行文件即可运行
- 优点：学生可以直接在代码中看到着色器源码
- 缺点：着色器代码无法获得 GLSL 语法高亮（可接受）

### Decision 3: 项目结构

```
project/
├── CMakeLists.txt          # CMake 构建配置
├── src/
│   ├── main.cpp            # 入口、窗口、渲染循环、键盘处理
│   ├── shader.h            # 着色器工具类（头文件实现）
│   └── effects.h           # 所有效果的实现（头文件，内联函数）
└── openspec/               # OpenSpec 变更管理
```

将效果实现放在头文件中，保持项目简洁，适合教学。

### Decision 4: 效果切换机制

使用函数指针数组或 std::function 数组存储各效果的初始化和绘制函数。
- 每个效果有 `setup()` 和 `draw()` 两个阶段
- `setup()` 在首次选择该效果时调用，创建 VAO/VBO 和编译着色器
- `draw()` 在每帧调用，执行绘制

### Decision 5: 深度测试效果设计

效果4 绘制两个部分重叠的三角形：
- 黄色三角形在 z=0.0
- 青色三角形在 z=-0.5（更靠近观察者）
- 启用深度测试后，青色三角形遮挡黄色三角形
- 两个三角形位置有偏移，形成部分重叠，便于观察遮挡关系

### Decision 6: 构建系统

使用 CMake，通过 vcpkg 或 find_package 查找 GLFW 和 GLEW 依赖。
