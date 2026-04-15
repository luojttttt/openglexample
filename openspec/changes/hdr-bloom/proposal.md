## Why

Effect 10 目前是 LDR 渲染——光照计算后直接在主 shader 里做 Reinhard Tone Mapping，无法实现 Bloom 泛光效果。Bloom 需要先把高亮区域（亮度超过阈值）提取出来，做高斯模糊，再叠加回原图，这必须在 HDR FBO 中完成。

用户需要一个能**直观展示 HDR Bloom 效果的教学示例**：光照强度低时几乎没有 bloom，光照强时金属高光和 emissive 区域产生明显泛光。

## What Changes

- 新增 `Effect11_HdrBloom` 类，使用同一个 Mimic glTF 模型
- 引入 **3-pass 渲染管线**：
  1. **Geometry Pass**：渲染场景到 HDR FBO（RGBA16F），同时输出亮度超阈值的 Bright Pass 到第二个颜色附件
  2. **Blur Pass**：对 Bright Pass 做两次 Ping-Pong 高斯模糊（水平 + 垂直，各 5 次迭代）
  3. **Composite Pass**：HDR 场景 + 模糊后的 Bloom 叠加，做 Tone Mapping + Gamma
- UI 面板暴露：光照强度、Bloom 强度、Bloom 阈值、曝光值

## Capabilities

### New Capabilities
- `hdr-fbo`: GL_RGBA16F 帧缓冲，支持超出 0-1 范围的 HDR 光照值
- `bloom-bright-pass`: MRT（Multiple Render Targets）提取亮度超阈值区域
- `bloom-blur`: Ping-Pong 高斯模糊，水平+垂直分离卷积
- `bloom-composite`: HDR Tone Mapping（曝光 + Reinhard）+ Bloom 叠加

### Modified Capabilities
- `effect-list`: 新增 Effect 11

## Impact

- `src/effects.h`: 新增 `Effect11_HdrBloom`
- `shaders/effect11/geometry.vert` + `geometry.frag`: 场景渲染，MRT 输出
- `shaders/effect11/blur.vert` + `blur.frag`: 高斯模糊（方向由 uniform 控制）
- `shaders/effect11/composite.vert` + `composite.frag`: 最终合成
- `src/main.cpp`: 注册 Effect11，camera/mouse 加 index 10
