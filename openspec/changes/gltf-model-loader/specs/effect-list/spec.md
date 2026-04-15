## MODIFIED Requirements

### Requirement: Effect 列表包含所有示例
UI 面板 SHALL 显示 Effect 1-10 的选择按钮，选中 Effect 10 时加载并渲染 glTF 模型。

#### Scenario: 切换到 Effect 10
- **WHEN** 用户点击 UI 中的 "10. glTF PBR Model" 按钮
- **THEN** 场景切换为 Mimic glTF 模型，使用标准 PBR Metallic-Roughness 渲染
