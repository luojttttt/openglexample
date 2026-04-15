# PBR 材质渲染 - 设计

## Context

在冯氏光照（效果6）基础上，实现基于物理的渲染（PBR）。使用金属度-粗糙度工作流，配合 5 张 PBR 贴图。

## Goals / Non-Goals

**Goals:**
- 实现完整的 Cook-Torrance BRDF（GGX NDF + Schlick-GGX 几何 + Schlick 菲涅尔）
- 加载并使用 albedo/normal/metallic/roughness/ao 五张贴图
- 4 个点光源环绕照亮立方体
- 复用摄像机控制

**Non-Goals:**
- 不实现 IBL（基于图像的光照）
- 不实现多物体场景
- 不实现 HDR 色调映射

## Decisions

### Decision 1: 纹理加载

使用 stb_image 单头文件库加载 PNG 贴图。将 stb_image.h 放在 src/ 目录下。
vcpkg 中也有 stb，但单头文件方式更简单直接。

### Decision 2: 顶点数据格式

位置(x,y,z) + 法线(nx,ny,nz) + 纹理坐标(u,v)，共 8 个 float 每顶点。
立方体 36 个顶点，每个面 6 个顶点（2 个三角形）。

### Decision 3: PBR 着色器

片段着色器实现：
1. 从贴图采样：albedo, normal(切线空间), metallic, roughness, ao
2. 法线贴图：从切线空间转换到世界空间
3. Cook-Torrance BRDF：
   - NDF: Trowbridge-Reitz GGX
   - Geometry: Schlick-GGX + Smith's method
   - Fresnel: Schlick's approximation
4. 反射方程离散近似：对每个光源计算 Lo，累加
5. 最终颜色 = Lo + ambient(ambientOcclusion * albedo * 0.03)

### Decision 4: 光源配置

4 个点光源，分布在立方体周围不同位置和颜色：
- 光源1: 位置(0,0,5), 暖白色(300,300,300)
- 光源2: 位置(5,0,0), 绿色(0,300,0)
- 光源3: 位置(-5,0,0), 蓝色(0,0,300)
- 光源4: 位置(0,5,0), 红色(300,0,0)

### Decision 5: 法线贴图处理

使用 TBN 矩阵将法线从切线空间转换到世界空间。
TBN 矩阵在顶点着色器中计算，通过 partial derivatives 方法（dFdx/dFdy），
避免需要额外的 tangent 属性。这种方法在片段着色器中计算，代码更简洁。
