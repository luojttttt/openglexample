# 实现任务

## 1. 数学工具

- [x] 1.1 创建 `src/math_utils.h`，实现 vec3 和 mat4 结构体
- [x] 1.2 实现 perspective、lookAt、translate、rotate 矩阵函数

## 2. 摄像机系统

- [x] 2.1 创建 `src/camera.h`，实现 Camera 类
- [x] 2.2 实现 WASD 键盘移动处理
- [x] 2.3 实现鼠标旋转处理
- [x] 2.4 实现滚轮缩放处理

## 3. 立方体效果

- [x] 3.1 在 `src/effects.h` 中添加 Effect5_CubeScene
- [x] 3.2 实现立方体顶点数据（36顶点，6面不同颜色）
- [x] 3.3 实现 MVP 矩阵着色器（uniform mat4 model/view/projection）
- [x] 3.4 实现立方体绘制

## 4. 主程序集成

- [x] 4.1 修改 main.cpp：添加鼠标回调和滚轮回调
- [x] 4.2 修改 main.cpp：添加 WASD 输入处理
- [x] 4.3 修改 main.cpp：添加 Tab 键切换鼠标捕获
- [x] 4.4 修改 main.cpp：注册效果5，更新 EFFECT_COUNT
- [x] 4.5 修改 shader.h：添加 setMat4 uniform 设置方法

## 5. 验证

- [x] 5.1 确认程序可编译运行
- [ ] 5.2 确认立方体正确渲染
- [ ] 5.3 确认 WASD 和鼠标控制正常
