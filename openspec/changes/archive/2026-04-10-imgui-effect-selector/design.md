# ImGui 效果选择器 - 设计

## Context

现有 OpenGL 教学演示程序使用键盘数字键切换效果，控制台打印菜单。需要集成 Dear ImGui 提供窗口内 UI 按钮。

## Goals / Non-Goals

**Goals:**
- 在 OpenGL 窗口内显示 ImGui 面板，用按钮替代键盘切换
- 每个效果显示名称和教学说明
- 保留键盘快捷键作为备选交互方式
- UI 面板简洁，不遮挡主要渲染区域

**Non-Goals:**
- 不做复杂的 UI 布局或主题定制
- 不添加参数调节滑块（后续任务可扩展）
- 不修改效果本身的渲染逻辑

## Decisions

### Decision 1: ImGui 集成方式

通过 vcpkg 安装 `imgui` 包，该包已包含 GLFW 和 OpenGL3 后端绑定。
- 使用 `imgui_impl_glfw.h` 和 `imgui_impl_opengl3.h` 后端
- 在渲染循环中：先绘制 3D 效果 → 再绘制 ImGui 覆盖层

### Decision 2: UI 面板布局

面板固定在窗口左侧，宽度约 250px：
- 顶部：标题 "OpenGL 教学演示"
- 中部：4 个效果选择按钮（纵向排列）
- 底部：当前效果的教学说明文字

### Decision 3: 效果元数据

为 Effect 基类添加 `name` 和 `description` 虚函数，每个效果返回自己的名称和说明文字。这样 UI 面板可以统一获取信息，无需硬编码。

### Decision 4: 按钮高亮

使用 ImGui 的 `ImGui::Button` 配合条件样式：当前选中效果的按钮使用不同颜色（通过 `ImGui::PushStyleColor`）。
