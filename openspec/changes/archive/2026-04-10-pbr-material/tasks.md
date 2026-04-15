# 实现任务

## 1. 纹理加载工具

- [x] 1.1 添加 stb_image.h（通过 vcpkg 安装 stb）
- [x] 1.2 创建纹理加载辅助函数（texture_loader.h）

## 2. PBR 效果实现

- [x] 2.1 在 effects.h 中添加 Effect7_PBR
- [x] 2.2 实现带纹理坐标的立方体顶点数据
- [x] 2.3 实现 PBR 着色器（Cook-Torrance BRDF）
- [x] 2.4 实现纹理加载和绑定
- [x] 2.5 实现 draw() 方法

## 3. 主程序集成

- [x] 3.1 修改 main.cpp：注册效果7，更新 EFFECT_COUNT
- [x] 3.2 修改 CMakeLists.txt：添加 stb 依赖

## 4. 验证

- [x] 4.1 确认程序可编译运行
- [ ] 4.2 确认 PBR 材质正确渲染
