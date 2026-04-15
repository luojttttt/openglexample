# effects Specification

## Purpose
TBD - created by archiving change opengl-demo-program. Update Purpose after archive.
## Requirements
### Requirement: 效果1 - 三个点

The program SHALL draw three independent points to demonstrate the GL_POINTS primitive type.

#### Scenario: 绘制三个点

- **WHEN** 用户选择效果1
- **THEN** 在屏幕上绘制三个白色的大点（点大小设为 10.0 像素）
- **AND** 三个点分别位于 (-0.5, 0.0)、(0.0, 0.5)、(0.5, 0.0)
- **AND** 使用简单的顶点着色器（仅传递位置）和片段着色器（输出白色）

### Requirement: 效果2 - 一个三角形

The program SHALL draw a triangle to demonstrate the GL_TRIANGLES primitive type.

#### Scenario: 绘制三角形

- **WHEN** 用户选择效果2
- **THEN** 在屏幕上绘制一个白色填充三角形
- **AND** 三角形顶点位于 (-0.5, -0.5)、(0.5, -0.5)、(0.0, 0.5)
- **AND** 使用简单的顶点着色器和片段着色器（输出白色）

### Requirement: 效果3 - 顶点颜色插值

The program SHALL assign different colors to three triangle vertices to demonstrate vertex attributes and fragment shader color interpolation.

#### Scenario: 绘制彩色三角形

- **WHEN** 用户选择效果3
- **THEN** 绘制一个三角形，三个顶点颜色分别为红色(1,0,0)、绿色(0,1,0)、蓝色(0,0,1)
- **AND** 三角形内部颜色通过插值平滑过渡
- **AND** 顶点着色器接收位置属性(aPos)和颜色属性(aColor)
- **AND** 顶点着色器将颜色传递给片段着色器
- **AND** 片段着色器使用插值后的颜色作为输出

### Requirement: 效果4 - 深度测试

The program SHALL display two overlapping triangles to demonstrate depth values and depth test behavior.

#### Scenario: 绘制重叠三角形（启用深度测试）

- **WHEN** 用户选择效果4
- **THEN** 绘制两个部分重叠的三角形
- **AND** 启用深度测试 GL_DEPTH_TEST
- **AND** 第一个三角形为黄色，位于 z=0.0 平面
- **AND** 第二个三角形为青色，位于 z=-0.5 平面（更靠近观察者）
- **AND** 重叠区域显示青色三角形（因为其深度值更小，通过了深度测试）

#### Scenario: 深度测试对比说明

- **WHEN** 效果4渲染时
- **THEN** 在控制台打印说明文字，解释深度测试的原理
- **AND** 说明哪个三角形在前、为什么

