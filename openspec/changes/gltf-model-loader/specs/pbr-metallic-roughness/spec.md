## ADDED Requirements

### Requirement: 标准 PBR Metallic-Roughness 渲染
Shader SHALL 按 glTF 2.0 PBR 规范处理贴图通道，正确计算光照。

#### Scenario: metallicRoughness 贴图通道拆分
- **WHEN** 采样 metallicRoughnessTexture
- **THEN** G 通道作为 roughness，B 通道作为 metallic

#### Scenario: emissive 叠加
- **WHEN** 材质有 emissiveTexture（如眼睛）
- **THEN** emissive 颜色叠加到最终输出，不受光照影响

#### Scenario: 法线贴图应用
- **WHEN** 材质有 normalTexture 且顶点包含 TANGENT
- **THEN** 使用 glTF 提供的 tangent 构建 TBN 矩阵，正确变换法线

#### Scenario: 无贴图时降级
- **WHEN** 某贴图 id 为 0（未加载）
- **THEN** 使用默认值（baseColor=白, metallic=0, roughness=0.5）
