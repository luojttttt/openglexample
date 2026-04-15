# 冯氏光照模型 + 聚光灯

## Why

需要添加一个冯氏光照模型（Phong Lighting）的演示效果，使用聚光灯（Spotlight）光源，让学生直观理解环境光（Ambient）、漫反射（Diffuse）和镜面反射（Specular）三个光照分量，以及聚光灯的衰减和切角效果。

## What Changes

- 添加效果6：冯氏光照模型 + 聚光灯
- 立方体顶点数据增加法线属性
- 着色器实现 Phong 光照计算（Ambient + Diffuse + Specular）
- 聚光灯从摄像机位置发出，方向跟随摄像机朝向
- 物体使用统一颜色而非面颜色

## Capabilities

### New Capabilities
- `effect-phong-spotlight`: 冯氏光照模型 + 聚光灯演示效果

## Impact

- `src/effects.h`: 添加 Effect6_PhongSpotlight
- `src/main.cpp`: 注册效果6，更新 EFFECT_COUNT
