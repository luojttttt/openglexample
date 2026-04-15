# 阴影映射 (Shadow Mapping)

## Why

需要展示经典的 Shadow Mapping 技术，包括方向光、聚光灯、点光源三种阴影方式。通过 depth bias 滑块让学生直观理解阴影痤疮（shadow acne）和 Peter Panning 问题。

## What Changes

- 添加效果8：阴影映射演示
- 场景：平面地面 + 球体，使用 PBR 无贴图（默认参数）
- 三种光源阴影：方向光、聚光灯、点光源，可切换
- Depth bias 暴露为 ImGui 滑块
- 阴影贴图 FBO + 深度着色器

## Capabilities

### New Capabilities
- `effect-shadow`: 阴影映射效果，支持三种光源和 depth bias 调节

## Impact

- `src/effects.h`: 添加 Effect8_Shadow
- `src/main.cpp`: 注册效果8
