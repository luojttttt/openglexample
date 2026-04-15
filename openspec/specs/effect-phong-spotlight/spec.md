# effect-phong-spotlight Specification

## Purpose
TBD - created by archiving change phong-spotlight. Update Purpose after archive.
## Requirements
### Requirement: 冯氏光照模型渲染

The program SHALL render a rotating cube using Phong lighting model with a spotlight.

#### Scenario: 绘制光照立方体

- **WHEN** 用户选择效果6
- **THEN** 渲染一个旋转的立方体，使用冯氏光照模型
- **AND** 光照包含三个分量：环境光（Ambient）、漫反射（Diffuse）、镜面反射（Specular）
- **AND** 立方体使用统一物体颜色（如浅灰色），而非面颜色
- **AND** 顶点数据包含法线属性（aNormal）

#### Scenario: 聚光灯效果

- **WHEN** 效果6渲染时
- **THEN** 聚光灯从摄像机位置发出
- **AND** 聚光灯方向跟随摄像机朝向
- **AND** 聚光灯有内切角和外切角，产生边缘柔和效果
- **AND** 聚光灯有距离衰减

### Requirement: 摄像机交互

The program SHALL support the same camera controls as Effect5 for Effect6.

#### Scenario: 摄像机控制

- **WHEN** 效果6激活时
- **THEN** 支持与效果5相同的 WASD + 鼠标左键控制方式
- **AND** 聚光灯跟随摄像机移动和旋转

### Requirement: 效果说明

The program SHALL display teaching description for the Phong lighting effect.

#### Scenario: 显示说明

- **WHEN** 效果6被选中
- **THEN** ImGui 面板显示冯氏光照模型和聚光灯的教学说明

