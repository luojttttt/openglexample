# PBR 材质渲染

## Why

在冯氏光照模型之后，需要展示基于物理的渲染（PBR）模型。PBR 使用金属度-粗糙度工作流，配合 albedo、normal、metallic、roughness、ao 五张贴图，实现更真实的光照效果。学生可以对比冯氏光照和 PBR 的差异。

## What Changes

- 添加效果7：PBR 材质渲染
- 加载 res/texture/ 下的 5 张 PBR 贴图（albedo, normal, metallic, roughness, ao）
- 实现 PBR 着色器（Cook-Torrance BRDF）
- 使用点光源（可多个）照亮立方体
- 立方体顶点数据增加纹理坐标

## Capabilities

### New Capabilities
- `effect-pbr`: PBR 材质渲染效果，使用金属度-粗糙度工作流

## Impact

- `src/effects.h`: 添加 Effect7_PBR
- `src/main.cpp`: 注册效果7，更新 EFFECT_COUNT
- `CMakeLists.txt`: 添加 stb_image 依赖，配置资源文件复制
