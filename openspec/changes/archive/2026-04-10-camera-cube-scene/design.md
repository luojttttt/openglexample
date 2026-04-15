# 摄像机立方体场景 - 设计

## Context

在现有4个2D效果基础上，添加第一个3D效果。需要引入摄像机系统、MVP矩阵变换和透视投影。

## Goals / Non-Goals

**Goals:**
- 实现 FPS 风格摄像机（WASD + 鼠标）
- 渲染一个6面不同颜色的立方体
- 使用 MVP 矩阵变换展示3D渲染管线
- 与现有 ImGui 面板集成

**Non-Goals:**
- 不实现纹理贴图
- 不实现光照模型
- 不实现多物体场景

## Decisions

### Decision 1: 数学库

手写轻量级矩阵运算，不引入 GLM 依赖。实现一个简单的 mat4 结构体，支持：
- 透视投影矩阵 (perspective)
- lookAt 矩阵 (lookAt)
- 矩阵乘法
- 平移和旋转矩阵

这样学生可以直接看到矩阵运算的实现，教学价值更高。

### Decision 2: Camera 类设计

Camera 类包含：
- Position (vec3): 摄像机位置
- Front (vec3): 前方向量
- Up (vec3): 上方向量
- Yaw/Pitch: 欧拉角
- FOV: 视场角
- MovementSpeed: 移动速度
- MouseSensitivity: 鼠标灵敏度

提供方法：
- `getViewMatrix()`: 返回 lookAt 矩阵
- `processKeyboard()`: 处理 WASD 输入
- `processMouseMovement()`: 处理鼠标移动
- `processMouseScroll()`: 处理滚轮

### Decision 3: 鼠标捕获模式

效果5 激活时，默认不捕获鼠标（用户可以操作 ImGui 面板）。
按 Tab 键切换鼠标捕获模式：
- 捕获模式：鼠标隐藏并锁定到窗口中心，用于旋转视角
- 非捕获模式：鼠标正常显示，可操作 UI

### Decision 4: 立方体数据

立方体 36 个顶点（6 面 × 2 三角形 × 3 顶点），每面一个颜色：
- 前面：红色 (1,0,0)
- 后面：绿色 (0,1,0)
- 上面：蓝色 (0,0,1)
- 下面：黄色 (1,1,0)
- 右面：青色 (0,1,1)
- 左面：品红 (1,0,1)
