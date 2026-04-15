# effect-pbr Specification

## Purpose
TBD - created by archiving change pbr-material. Update Purpose after archive.
## Requirements
### Requirement: PBR 渲染

The program SHALL render a rotating cube using PBR (Physically Based Rendering) with metallic-roughness workflow.

#### Scenario: 绘制 PBR 立方体

- **WHEN** 用户选择效果7
- **THEN** 渲染一个旋转的立方体，使用 PBR 材质
- **AND** 加载并使用 5 张 PBR 贴图：albedo, normal, metallic, roughness, ao
- **AND** 使用 Cook-Torrance BRDF 模型
- **AND** 使用 4 个点光源环绕照亮立方体
- **AND** 启用深度测试

#### Scenario: PBR 着色器

- **WHEN** PBR 效果渲染时
- **THEN** 顶点着色器接收位置、法线、纹理坐标属性
- **AND** 片段着色器实现完整的 PBR 计算：
  - 法线分布函数 (NDF): Trowbridge-Reitz GGX
  - 几何函数: Schlick-GGX + Smith's method
  - 菲涅尔方程: Schlick's approximation
- **AND** 最终颜色 = 反射方程的离散近似

### Requirement: 纹理加载

The program SHALL load PNG texture files using stb_image.

#### Scenario: 加载 PBR 贴图

- **WHEN** 效果7 初始化
- **THEN** 从 res/texture/ 目录加载 5 张贴图
- **AND** 每张贴图正确绑定到对应的纹理单元
- **AND** 如果贴图加载失败，在控制台打印错误信息

### Requirement: 摄像机交互

The program SHALL support the same camera controls as Effect5/6 for Effect7.

#### Scenario: 摄像机控制

- **WHEN** 效果7激活时
- **THEN** 支持与效果5/6相同的 WASD + 鼠标左键控制方式

