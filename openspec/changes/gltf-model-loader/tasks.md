## 1. 引入 tinygltf

- [x] 1.1 下载 `tiny_gltf.h`（单头文件）放入 `src/`
- [x] 1.2 下载 tinygltf 依赖的 `json.hpp`（nlohmann）放入 `src/`

## 2. 实现 gltf_loader.h

- [x] 2.1 定义 `GltfMaterial` 结构体（baseColorTex, metallicRoughTex, normalTex, emissiveTex）
- [x] 2.2 定义 `GltfMesh` 结构体（VAO, VBO, EBO, indexCount, materialIndex）
- [x] 2.3 实现 `loadGltf(path)` 函数，用 tinygltf 解析 .gltf 文件
- [x] 2.4 遍历 model.meshes/primitives，提取 POSITION/NORMAL/TANGENT/TEXCOORD_0/indices
- [x] 2.5 创建 interleaved VBO 并设置 VAO attrib（location 0-3）
- [x] 2.6 遍历 model.materials，用 stb_image 加载对应贴图，填充 GltfMaterial

## 3. 实现 shaders/effect10/

- [x] 3.1 创建 `shaders/effect10/vert.glsl`，输出 FragPos/Normal/Tangent/Bitangent/TexCoords
- [x] 3.2 创建 `shaders/effect10/frag.glsl`，实现标准 PBR Metallic-Roughness
- [x] 3.3 Frag shader 正确拆分 metallicRoughness（G=roughness, B=metallic）
- [x] 3.4 Frag shader 支持 emissive 叠加
- [x] 3.5 Frag shader 使用 glTF tangent 构建 TBN（含 handedness w 分量）

## 4. 实现 Effect10_GltfModel

- [x] 4.1 在 `src/effects.h` 新增 `Effect10_GltfModel` 类，继承 `Effect`
- [x] 4.2 `init()` 中调用 `loadGltf()` 加载 Mimic 模型，初始化 shader
- [x] 4.3 `render()` 中遍历所有 GltfMesh，绑定对应 GltfMaterial 贴图并绘制
- [x] 4.4 设置合适的模型 transform（scale/位置）使模型居中显示
- [x] 4.5 集成自由摄像机（复用现有 Camera 类）

## 5. UI 集成

- [x] 5.1 在 `main.cpp` 或 effects 列表中注册 Effect10
- [x] 5.2 UI 面板新增 "10. glTF PBR Model" 按钮

## 6. 验证

- [ ] 6.1 编译通过，无 stb_image 重定义错误
- [ ] 6.2 模型正确显示，两个材质区域（眼睛/肢体）可见
- [ ] 6.3 眼睛 emissive 发光效果可见
- [ ] 6.4 转动视角时法线贴图细节正确
