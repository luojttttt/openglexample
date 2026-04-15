# 实现任务

## 1. 安装依赖

- [x] 1.1 通过 vcpkg 安装 imgui
- [x] 1.2 更新 CMakeLists.txt 添加 imgui 依赖

## 2. 修改效果结构

- [x] 2.1 为 Effect 基类添加 `name()` 和 `description()` 虚函数
- [x] 2.2 为每个效果实现 `name()` 和 `description()` 方法

## 3. 集成 ImGui

- [x] 3.1 修改 main.cpp：添加 ImGui 头文件和初始化代码
- [x] 3.2 实现 ImGui UI 面板绘制函数（按钮 + 说明文字）
- [x] 3.3 修改渲染循环：先绘制效果，再绘制 ImGui 覆盖层
- [x] 3.4 添加 ImGui 清理代码

## 4. 验证

- [x] 4.1 确认程序可编译运行
- [ ] 4.2 确认 UI 按钮可切换效果
- [ ] 4.3 确认效果说明文字正确显示
