# imgui-panel Specification

## Purpose
TBD - created by archiving change imgui-effect-selector. Update Purpose after archive.
## Requirements
### Requirement: 效果选择交互

The program SHALL provide ImGui-based UI buttons for effect selection, replacing the console menu as the primary interaction method.

#### Scenario: 显示效果选择面板

- **WHEN** 程序运行中
- **THEN** 在 OpenGL 窗口左侧显示一个 ImGui 面板
- **AND** 面板包含 4 个效果选择按钮，分别对应效果1-4
- **AND** 当前选中的效果按钮高亮显示

#### Scenario: 点击按钮切换效果

- **WHEN** 用户点击某个效果按钮
- **THEN** 当前渲染效果切换为该按钮对应的效果
- **AND** 按钮高亮状态更新

#### Scenario: 键盘快捷键保留

- **WHEN** 用户按下数字键 1-4
- **THEN** 效果同样切换，UI 按钮高亮同步更新

### Requirement: 效果说明显示

The program SHALL display effect name and description in the ImGui panel.

#### Scenario: 显示当前效果信息

- **WHEN** 某个效果被选中
- **THEN** 面板中显示该效果的名称和简要教学说明
- **AND** 说明文字帮助理解该效果演示的 OpenGL 概念

### Requirement: ImGui 初始化与清理

The program SHALL properly initialize and clean up Dear ImGui with GLFW and OpenGL3 backends.

#### Scenario: ImGui 初始化

- **WHEN** 程序启动，GLFW 窗口和 OpenGL 上下文创建后
- **THEN** 初始化 ImGui 上下文
- **AND** 初始化 ImGui GLFW 后端（绑定窗口和回调）
- **AND** 初始化 ImGui OpenGL3 后端

#### Scenario: ImGui 清理

- **WHEN** 程序退出
- **THEN** 清理 ImGui OpenGL3 后端
- **AND** 清理 ImGui GLFW 后端
- **AND** 销毁 ImGui 上下文

