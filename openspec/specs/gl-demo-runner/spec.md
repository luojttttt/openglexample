# gl-demo-runner Specification

## Purpose
TBD - created by archiving change opengl-demo-program. Update Purpose after archive.
## Requirements
### Requirement: 窗口创建与管理

The program SHALL create an OpenGL context window for rendering demo effects.

#### Scenario: 程序启动

- **WHEN** 程序启动
- **THEN** 创建一个 800x600 的 GLFW 窗口，标题为 "OpenGL 教学演示"
- **AND** 初始化 GLEW 以加载 OpenGL 扩展

#### Scenario: 窗口关闭

- **WHEN** 用户关闭窗口或按下 ESC 键
- **THEN** 程序清理资源并正常退出

### Requirement: 效果选择菜单

The program SHALL display an effect list in the console and SHALL allow the user to switch effects via keyboard number keys.

#### Scenario: 显示菜单

- **WHEN** 程序启动
- **THEN** 在控制台打印效果选择列表：
  - 按 1: 三个点
  - 按 2: 一个三角形
  - 按 3: 顶点颜色插值
  - 按 4: 深度测试
  - 按 ESC: 退出

#### Scenario: 切换效果

- **WHEN** 用户按下数字键 1-4
- **THEN** 当前渲染效果切换为对应编号的效果
- **AND** 在控制台打印当前选中的效果名称

### Requirement: 着色器管理

The program SHALL provide shader compilation and linking utility functionality.

#### Scenario: 编译着色器

- **WHEN** 给定顶点着色器和片段着色器源码
- **THEN** 编译并链接为一个着色器程序
- **AND** 如果编译失败，在控制台打印错误信息

### Requirement: 渲染循环

The program SHALL continuously run a render loop, clearing buffers each frame and drawing the currently selected effect.

#### Scenario: 每帧渲染

- **WHEN** 渲染循环运行中
- **THEN** 清除颜色缓冲区和深度缓冲区（如启用）
- **AND** 调用当前效果的绘制函数
- **AND** 交换前后缓冲区

