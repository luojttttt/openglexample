# 摄像机立方体场景

## Why

需要添加一个3D场景效果，展示透视投影和摄像机系统。通过 WASD 键盘移动和鼠标旋转控制摄像机，让学生直观理解3D空间中视角变化和透视投影的原理。

## What Changes

- 添加 Camera 类，支持 FPS 风格的摄像机控制（WASD 移动 + 鼠标旋转）
- 添加效果5：渲染一个彩色立方体，使用 MVP 矩阵变换
- 在 ImGui 面板中添加效果5 按钮
- 效果5 激活时捕获鼠标用于视角控制

## Capabilities

### New Capabilities
- `camera-system`: FPS 风格摄像机，支持 WASD 移动和鼠标旋转
- `effect-cube-scene`: 3D 立方体场景，使用透视投影和 MVP 变换

## Impact

- `src/camera.h`: 新建，Camera 类实现
- `src/effects.h`: 添加 Effect5_CubeScene
- `src/main.cpp`: 添加鼠标回调、WASD 输入处理、效果5 注册
