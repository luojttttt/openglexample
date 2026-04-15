## ADDED Requirements

### Requirement: 加载 glTF 文件
系统 SHALL 使用 tinygltf 解析分离式 glTF 2.0 文件（.gltf + .bin + textures/），提取所有 mesh 的顶点数据并上传至 GPU。

#### Scenario: 正确提取顶点属性
- **WHEN** 加载包含 POSITION、NORMAL、TANGENT、TEXCOORD_0 的 glTF mesh
- **THEN** 每个属性被正确绑定到对应的 VAO attrib location（0=pos, 1=normal, 2=tangent, 3=uv）

#### Scenario: 支持多 Mesh 多 Material
- **WHEN** glTF 文件包含多个 primitive（如 MimicEye、MimicLimbs）
- **THEN** 每个 primitive 生成独立的 GltfMesh，并记录其 materialIndex

#### Scenario: 贴图加载成功
- **WHEN** glTF material 引用 baseColorTexture、metallicRoughnessTexture、normalTexture、emissiveTexture
- **THEN** 对应 PNG 文件被加载为 GL_TEXTURE_2D，返回有效的 GLuint id
