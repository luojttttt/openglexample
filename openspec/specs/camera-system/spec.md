# camera-system Specification

## Purpose
TBD - created by archiving change camera-cube-scene. Update Purpose after archive.
## Requirements
### Requirement: FPS 摄像机控制

The program SHALL provide an FPS-style camera that supports WASD keyboard movement and mouse rotation.

#### Scenario: WASD 移动

- **WHEN** 效果5 被选中且用户按下 W/A/S/D 键
- **THEN** 摄像机分别向前/左/后/右移动
- **AND** 移动速度基于 deltaTime 计算，确保帧率无关

#### Scenario: 鼠标旋转

- **WHEN** 效果5 被选中且用户移动鼠标
- **THEN** 摄像机根据鼠标偏移量旋转（偏航和俯仰）
- **AND** 俯仰角限制在 -89° 到 89° 之间

#### Scenario: 鼠标滚轮缩放

- **WHEN** 效果5 被选中且用户滚动鼠标滚轮
- **THEN** 摄像机的 FOV（视场角）相应调整
- **AND** FOV 限制在 1° 到 45° 之间

### Requirement: 摄像机矩阵计算

The camera SHALL compute View matrix using lookAt transformation.

#### Scenario: 获取 View 矩阵

- **WHEN** 需要渲染3D场景
- **THEN** 摄像机根据当前位置和朝向计算 lookAt 矩阵
- **AND** 矩阵包含正确的 camera position, target, 和 up 向量

