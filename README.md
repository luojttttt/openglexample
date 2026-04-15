# OpenGL Teaching Demo

一个用于教学的 OpenGL 渐进式示例程序，涵盖从基础点线三角形到 PBR 材质、阴影贴图、HDR + Bloom 的完整渲染流程。

---

## 示例列表

| 编号 | 名称 | 知识点 |
|------|------|--------|
| 1 | Three Points (GL_POINTS) | VBO、VAO、顶点着色器基础 |
| 2 | Triangle (GL_TRIANGLES) | 基础三角形绘制 |
| 3 | Vertex Color Interpolation | 顶点颜色插值、varying |
| 4 | Depth Test | 深度缓冲、GL_DEPTH_TEST |
| 5 | 3D Cube + Camera (MVP) | Model/View/Projection 矩阵、摄像机 |
| 6 | Phong Lighting + Spotlight | Phong 光照模型、聚光灯 |
| 7 | PBR Material (Cook-Torrance) | PBR、GGX、金属度/粗糙度工作流 |
| 8 | Shadow Mapping | 深度贴图、阴影偏移、PCF 软阴影 |
| 9 | glTF PBR Model | 加载 glTF 2.0 模型，含法线贴图 |
| 10 | HDR + Bloom | HDR 帧缓冲、亮度提取、高斯模糊 |

---

## 运行环境要求

- Windows 10 / 11（64 位）
- 显卡驱动支持 **OpenGL 3.3 Core Profile**（近 5 年内的显卡均支持）
- Visual Studio 2019 或 2022（含 C++ 桌面开发工作负载）
- CMake 3.10+
- Git

---

## 构建步骤

### 第一步：克隆仓库（含 vcpkg 子模块）

```bash
git clone --recurse-submodules <仓库地址>
cd example
```

如果已经 clone 但忘了加 `--recurse-submodules`：

```bash
git submodule update --init --recursive
```

---

### 第二步：初始化 vcpkg

如果你的项目中还没有 vcpkg（例如未使用 `--recurse-submodules` 且子模块为空），可以手动下载：

```bash
# 方式一：通过 Git 克隆 vcpkg 到项目目录
git clone https://github.com/microsoft/vcpkg.git

# 方式二：从 GitHub 下载 ZIP 压缩包
# 访问 https://github.com/microsoft/vcpkg/releases 下载最新版本，解压到项目根目录并命名为 vcpkg
```

> 💡 确保 `vcpkg` 文件夹位于项目根目录下。

然后运行引导脚本来初始化 vcpkg：

```bash
cd vcpkg
bootstrap-vcpkg.bat
cd ..
```

---

### 第三步：安装依赖库

通过 vcpkg 安装以下四个依赖（x64-windows）：

```bash
vcpkg\vcpkg.exe install glfw3:x64-windows
vcpkg\vcpkg.exe install glew:x64-windows
vcpkg\vcpkg.exe install imgui[glfw-binding,opengl3-binding]:x64-windows
vcpkg\vcpkg.exe install stb:x64-windows
```

> ⏳ 首次安装需要下载编译，约需 5~10 分钟，请耐心等待。

---

### 第四步：配置 CMake

```bash
cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=vcpkg/scripts/buildsystems/vcpkg.cmake -DVCPKG_TARGET_TRIPLET=x64-windows
```

---

### 第五步：编译

```bash
cmake --build build --config Release
```

编译成功后，可执行文件位于 `build/Release/gl_demo.exe`。

---

### 第六步：运行

**必须从项目根目录运行**，否则找不到 `shaders/` 和 `res/` 目录：

```bash
cd h:\G143\ppt\example
build\Release\gl_demo.exe
```

> ⚠️ 直接双击 `build/Release/gl_demo.exe` 会因工作目录不对导致 shader 加载失败，请从项目根目录运行，或使用下面的快捷方式。

---

## 快捷运行方式

在项目根目录创建一个 `run.bat`：

```bat
@echo off
cd /d %~dp0
build\Release\gl_demo.exe
```

双击 `run.bat` 即可。

---

## 打包发布（给没有开发环境的电脑）

运行打包脚本：

```bash
package.bat
```

打包结果在 `dist\gl_demo\` 目录，内含：

```
dist\gl_demo\
├── gl_demo.exe
├── glew32.dll
├── glfw3.dll
├── shaders\
└── res\
```

将此文件夹压缩后发给对方，解压后直接双击 `gl_demo.exe` 运行，**无需安装任何环境**。

---

## 项目结构

```
example/
├── src/
│   ├── main.cpp            # 主循环、ImGui 面板、事件处理
│   ├── effects.h           # 所有 Effect 类实现（Effect1~Effect11）
│   ├── camera.h            # 摄像机（FPS 风格）
│   ├── shader.h            # Shader 加载工具
│   ├── texture_loader.h    # stb_image 纹理加载
│   ├── gltf_loader.h       # tinygltf glTF 2.0 加载器
│   ├── math_utils.h        # vec3/mat4 数学库
│   └── imgui_backends/     # ImGui GLFW + OpenGL3 后端
├── shaders/
│   ├── effect1/            # 各示例对应的 GLSL shader
│   ├── effect2/
│   ├── ...
│   └── effect11/
├── res/
│   ├── texture/            # PBR 贴图（示例7）
│   └── hk_p30l_reupload/   # HK P30L 手枪 glTF 模型（示例9/10）
├── vcpkg/                  # 依赖管理（Git 子模块）
├── CMakeLists.txt
├── package.bat             # 打包发布脚本
└── README.md
```

---

## 操作说明

| 操作 | 说明 |
|------|------|
| 数字键 `1`~`9` | 快速切换示例 |
| `ESC` | 退出程序 |
| 鼠标左键拖拽 | 旋转摄像机（示例 5~10） |
| `WASD` | 移动摄像机（示例 5~10） |
| 鼠标滚轮 | 缩放 FOV（示例 5~10） |

---

## 常见问题

**Q: 运行后黑屏或 shader 报错？**  
A: 确认从项目根目录运行，不要直接双击 `build/Release/gl_demo.exe`。

**Q: 提示 `glew32.dll` 找不到？**  
A: 把 `build/Release/glew32.dll` 和 `glfw3.dll` 复制到 `gl_demo.exe` 同目录。

**Q: 显卡不支持 OpenGL 3.3？**  
A: 更新显卡驱动，或使用 Mesa 软件渲染器（性能较低）。

**Q: vcpkg install 报网络错误？**  
A: 设置代理后重试，或手动下载对应库的源码包放到 `vcpkg/downloads/` 目录。
