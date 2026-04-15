## 1. Shader 文件

- [ ] 1.1 创建 `shaders/effect11/geometry.vert` — 与 effect10 vert 相同，输出 FragPos/TBN/TexCoords
- [ ] 1.2 创建 `shaders/effect11/geometry.frag` — PBR 光照，MRT 双输出（hdrColor + brightPass）
- [ ] 1.3 创建 `shaders/effect11/blur.vert` — 全屏四边形顶点 shader
- [ ] 1.4 创建 `shaders/effect11/blur.frag` — 5-tap 高斯模糊，horizontal uniform 控制方向
- [ ] 1.5 创建 `shaders/effect11/composite.vert` — 全屏四边形顶点 shader
- [ ] 1.6 创建 `shaders/effect11/composite.frag` — 叠加 bloom + 曝光 Reinhard Tone Mapping

## 2. Effect11_HdrBloom 类

- [ ] 2.1 在 `src/effects.h` 定义 `Effect11_HdrBloom` 结构体，成员：shader×3、FBO×3、纹理×4、Camera、GltfModel、UI 参数
- [ ] 2.2 `setup()` 中创建 HDR FBO（MRT：hdrColorTex + brightTex + depthRBO）
- [ ] 2.3 `setup()` 中创建 Ping-Pong FBO×2（各含一张 RGBA16F 纹理）
- [ ] 2.4 `setup()` 中创建全屏 Quad VAO（-1~1 两个三角形）
- [ ] 2.5 `setup()` 中加载 glTF 模型和 3 套 shader
- [ ] 2.6 `draw()` 实现 Pass1：Geometry Pass，渲染模型到 HDR FBO
- [ ] 2.7 `draw()` 实现 Pass2：Ping-Pong blur，10次迭代
- [ ] 2.8 `draw()` 实现 Pass3：Composite，输出到默认帧缓冲
- [ ] 2.9 实现 UI 参数控制（ImGui sliders 直接内联在 draw 前）

## 3. 注册 Effect11

- [ ] 3.1 `main.cpp` 中 `EFFECT_COUNT` 改为 12
- [ ] 3.2 `effects.push_back(new Effect11_HdrBloom())`
- [ ] 3.3 `getActiveCamera`、`mouseButton`、`scroll`、`continuousInput` 判断加 `currentEffect == 10`

## 4. 验证

- [ ] 4.1 编译通过
- [ ] 4.2 光照强度调低时 bloom 很弱/看不见，调高时金属高光和眼睛有明显泛光
- [ ] 4.3 Bloom 强度为 0 时与普通 PBR 渲染相同
- [ ] 4.4 曝光滑条能明显影响画面亮暗
