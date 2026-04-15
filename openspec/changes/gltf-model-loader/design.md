## Context

项目已有 OBJ 加载器（`obj_loader.h`）和 PBR shader（Effect9）。目标是新增一个 Effect10，能够加载标准 glTF 2.0 文件（分离式：.gltf + .bin + textures/），并用正确的 Metallic-Roughness PBR 流程渲染。

glTF 结构：
- `scene.gltf`：JSON，描述 nodes/meshes/materials/textures/accessors/bufferViews
- `scene.bin`：顶点数据（position、normal、tangent、texcoord、indices）
- `textures/`：PNG 贴图，命名含语义（baseColor、metallicRoughness、normal、emissive）

## Goals / Non-Goals

**Goals:**
- 加载 glTF 的几何数据（position、normal、tangent、texcoord0、indices）
- 加载多材质（MimicEye、MimicLimbs），每个材质绑定对应贴图
- Shader 正确拆分 metallicRoughness 贴图（G=roughness，B=metallic）
- 支持 emissive 贴图（眼睛发光效果）
- 摄像机自由移动，可交互查看模型

**Non-Goals:**
- 不支持 glTF 动画（骨骼/变形）
- 不支持 glb 单文件格式（仅分离式 .gltf）
- 不支持多场景/多摄像机节点
- 不加载 AO 贴图（occlusion）

## Decisions

### Decision 1：使用 tinygltf 作为解析库

tinygltf 是 header-only 单文件库（`tiny_gltf.h`），无需 CMake 集成，直接放入 `src/` 即可。它内部集成了 stb_image（需要和我们现有的 stb_image 做宏隔离）。

- 替代方案：手写 JSON 解析器 → 复杂度过高，不适合教学项目
- 替代方案：cgltf → 同样 header-only，但 C API 不如 tinygltf 直观

### Decision 2：gltf_loader.h 输出统一数据结构

定义 `GltfMesh` 和 `GltfMaterial`，与现有 OBJ 加载器风格一致：

```cpp
struct GltfMaterial {
    GLuint baseColorTex    = 0;
    GLuint metallicRoughTex = 0;
    GLuint normalTex       = 0;
    GLuint emissiveTex     = 0;
};

struct GltfMesh {
    GLuint VAO, VBO, EBO;
    int indexCount;
    int materialIndex;
};
```

### Decision 3：Tangent 直接用 glTF 提供的（不手算）

glTF 规范要求导出时必须包含 tangent（TANGENT accessor，vec4，w 分量为 ±1 表示 handedness）。直接使用，避免用 dFdx/dFdy 手算 TBN 带来的精度问题。

### Decision 4：Shader 独立目录 shaders/effect10/

与其他 Effect 一致，frag shader 正确处理：
- `metallicRoughness.g` → roughness
- `metallicRoughness.b` → metallic
- emissive 叠加到最终颜色

## Risks / Trade-offs

- **stb_image 重定义** → tinygltf 内部有 stb_image，需要用宏 `TINYGLTF_NO_STB_IMAGE_WRITE` 和 `TINYGLTF_NO_INCLUDE_STB_IMAGE` 避免冲突
- **模型坐标系** → glTF 是右手 Y-up（和 OpenGL 一致），无需额外变换
- **模型尺寸未知** → 需要运行时根据 bounding box 自动缩放或手动调整 scale
