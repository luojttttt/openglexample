## Context

项目已有 Effect10 加载 Mimic glTF 模型，使用单 pass PBR 渲染。现在要新增 Effect11，复用同一模型，但升级为 HDR 多 pass 渲染管线实现 Bloom 效果。

## Goals / Non-Goals

**Goals:**
- HDR FBO（GL_RGBA16F）支持超范围光照值
- MRT：geometry pass 同时输出场景颜色和 bright pass
- Ping-Pong 高斯模糊（水平+垂直分离，5次迭代）
- Composite pass：曝光 Tone Mapping + Bloom 叠加
- UI 实时调整：光照强度 / Bloom 强度 / 阈值 / 曝光

**Non-Goals:**
- 不做 TAA/FXAA 抗锯齿
- 不做 Lens Dirt / Lens Flare
- 不做自适应曝光

## Architecture

```
┌─────────────────────────────────────────────────────────┐
│                   Pass 1: Geometry                       │
│  glTF Mesh → HDR FBO                                    │
│    Attachment 0: hdrColorTex   (RGBA16F) ← 场景全色    │
│    Attachment 1: brightTex     (RGBA16F) ← 亮度>阈值   │
│    Depth:        depthRBO      (RBO)                    │
└──────────────────────┬──────────────────────────────────┘
                       │
┌──────────────────────▼──────────────────────────────────┐
│                   Pass 2: Blur (x5 Ping-Pong)           │
│  pingpongFBO[0/1] 各一个 RGBA16F 纹理                   │
│  交替水平/垂直高斯模糊                                   │
└──────────────────────┬──────────────────────────────────┘
                       │
┌──────────────────────▼──────────────────────────────────┐
│                   Pass 3: Composite                      │
│  quadVAO → 默认帧缓冲                                   │
│  hdrColorTex + blurredBloomTex → Tone Map → 输出       │
└─────────────────────────────────────────────────────────┘
```

## Decisions

### Decision 1：MRT bright pass 在 geometry frag 里计算
bright pass 判断条件：`dot(color, vec3(0.2126, 0.7152, 0.0722)) > threshold`（感知亮度）。threshold 通过 uniform 传入，UI 可调。

### Decision 2：Ping-Pong blur 迭代 10 次（水平5+垂直5）
10次足以产生明显的柔和泛光，且不过度消耗性能。blur kernel 使用标准 5-tap 高斯权重。

### Decision 3：Tone Mapping 用曝光 Reinhard
`color = vec3(1.0) - exp(-hdrColor * exposure)`（曝光 Reinhard），比普通 Reinhard 更可控，exposure 通过 UI 暴露。

### Decision 4：复用 Effect10 的 gltfModel 数据
Effect11 不重复加载模型，而是在 `setup()` 时从 Effect10 拿模型数据引用（或重新加载同一路径）。简单起见，独立加载同一文件。

### Decision 5：FBO 尺寸跟随 viewport
FBO 在 `setup()` 时按固定 1200×900 创建（viewport 区域尺寸），窗口 resize 时不重建（教学程序窗口固定大小）。
