# ImGui 效果选择器

## Why

当前程序通过键盘数字键 1-4 切换效果，控制台打印菜单，交互方式不够直观。需要集成 Dear ImGui，在 OpenGL 窗口内提供按钮式 UI 来切换效果，提升教学演示的交互体验。

## What Changes

- 集成 Dear ImGui 到现有 GLFW+OpenGL3 程序
- 在窗口左侧或顶部添加效果选择按钮面板
- 每个效果按钮点击后切换到对应效果
- 显示当前效果名称和简要说明
- 移除控制台菜单打印（保留键盘快捷键作为备选）

## Capabilities

### Modified Capabilities
- `gl-demo-runner`: 添加 ImGui 初始化、渲染、清理逻辑；用 ImGui 按钮替代控制台菜单

### New Capabilities
- `imgui-panel`: ImGui UI 面板，包含效果选择按钮和效果说明文字

## Impact

- `CMakeLists.txt`: 添加 imgui 依赖
- `src/main.cpp`: 集成 ImGui 初始化/渲染/清理，添加 UI 面板绘制
- `src/effects.h`: 为每个效果添加名称和描述字段
