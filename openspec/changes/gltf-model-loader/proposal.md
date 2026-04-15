## Why

目前教学程序只支持 OBJ 格式，而 OBJ/MTL 使用 Phong 材质，无法原生承载标准 PBR（Metallic-Roughness）贴图信息。用户已下载一个标准 glTF 模型（FNAF Mimic），包含完整的 PBR 贴图集，需要直接加载并展示，作为 Effect10。

## What Changes

- 引入 **tinygltf**（单头文件库）作为 glTF 解析器
- 新增 `src/gltf_loader.h` — 封装 tinygltf，输出统一的 Mesh/Material 数据结构
- 新增 `shaders/effect10/` 目录，包含支持标准 PBR Metallic-Roughness 工作流的 vert/frag shader
- 新增 `Effect10_GltfModel` 类（在 `src/effects.h`），加载 Mimic 模型并渲染
- UI 面板新增 Effect 10 按钮

## Capabilities

### New Capabilities
- `gltf-loading`: 使用 tinygltf 解析 .gltf + .bin + 贴图，支持多 Mesh、多 Material
- `pbr-metallic-roughness`: 标准 PBR 着色器，正确读取 baseColor、metallicRoughness（G=粗糙度/B=金属度）、normal、emissive 贴图

### Modified Capabilities
- `effect-list`: Effect 列表新增第 10 项

## Impact

- `src/effects.h`: 新增 `Effect10_GltfModel` 类
- `src/gltf_loader.h`: 新文件，glTF 加载封装
- `shaders/effect10/vert.glsl`: 新文件
- `shaders/effect10/frag.glsl`: 新文件，标准 PBR Metallic-Roughness
- `CMakeLists.txt`: 无需修改（tinygltf 为 header-only）
- `res/mimicsecrets-of-the-mimic/source/fnaf_sotm_mimic/`: 模型资源目录（已存在）
