# 冯氏光照聚光灯 - 设计

## Context

在效果5（MVP + 摄像机）基础上，添加冯氏光照模型和聚光灯效果。这是光照教学的第一个示例。

## Goals / Non-Goals

**Goals:**
- 实现完整的冯氏光照模型（Ambient + Diffuse + Specular）
- 实现聚光灯效果（跟随摄像机，有切角和衰减）
- 立方体顶点数据包含法线
- 复用效果5的摄像机控制方式

**Non-Goals:**
- 不实现多光源
- 不实现材质系统（使用统一物体颜色）
- 不实现法线贴图

## Decisions

### Decision 1: 顶点数据格式

位置(x,y,z) + 法线(nx,ny,nz)，共 6 个 float 每顶点。
不再使用面颜色，改为统一物体颜色（通过 uniform 传入）。

### Decision 2: 着色器设计

顶点着色器：
- 输入：aPos, aNormal
- 输出：FragPos（世界空间）, Normal（世界空间）
- 需要用 model 矩阵的逆转置来变换法线

片段着色器：
- 实现 Phong 光照：Ambient + Diffuse + Specular
- 聚光灯：基于 lightDir 和 spotDir 的夹角计算
- 距离衰减：1.0 / (constant + linear * dist + quadratic * dist²)

### Decision 3: 聚光灯参数

- 位置：摄像机位置
- 方向：摄像机前方向
- 内切角：12.5°
- 外切角：17.5°
- 衰减：constant=1.0, linear=0.09, quadratic=0.032

### Decision 4: 法线矩阵

使用 model 矩阵的左上 3x3 子矩阵的逆转置来变换法线。
在着色器中计算：`mat3(transpose(inverse(model)))`。
虽然效率不高，但对于教学演示足够，且代码更直观。
