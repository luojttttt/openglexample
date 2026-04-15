#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include "effects.h"
#include "camera.h"

// ImGui
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

// 窗口尺寸
const int WINDOW_WIDTH = 1100;
const int WINDOW_HEIGHT = 700;
const int PANEL_WIDTH = 300;

// 当前选中的效果编号 (0-indexed)
int currentEffect = 0;
const int EFFECT_COUNT = 10;

// 所有效果实例
std::vector<Effect*> effects;

// 鼠标状态
float lastMouseX = 400.0f, lastMouseY = 300.0f;
bool firstMouse = true;
bool leftMouseDown = false;

// 时间
float deltaTime = 0.0f;
float lastFrame = 0.0f;

// 前向声明
Camera* getActiveCamera();

// 切换效果的辅助函数
void switchEffect(int newEffect) {
    if (newEffect < 0 || newEffect >= EFFECT_COUNT) return;
    if (newEffect != currentEffect) {
        currentEffect = newEffect;
        if (!effects[currentEffect]->initialized) {
            effects[currentEffect]->setup();
        }
        // 切换时清空所有纹理单元，防止上一个示例的贴图残留污染下一个
        for (int i = 7; i >= 0; i--) {
            glActiveTexture(GL_TEXTURE0 + i);
            glBindTexture(GL_TEXTURE_2D, 0);
        }
        // 切换到有摄像机的效果时，重置摄像机到默认位置
        Camera* cam = getActiveCamera();
        if (cam) {
            // Effect 9/10 是手枪模型，摄像机调整到能看全枪
            if (newEffect == 8 || newEffect == 9) {
                cam->Position = vec3(-2.5f, 0.4f, 0.0f);
                cam->Yaw = 5.8f; cam->Pitch = -6.3f;
            } else {
                cam->Position = vec3(0.0f, 3.0f, 5.0f);
                cam->Yaw = -90.0f; cam->Pitch = -25.0f;
            }
            cam->Fov = 45.0f;
            cam->updateCameraVectors();
        }
    }
}

// 获取当前效果的摄像机
Camera* getActiveCamera() {
    if (currentEffect == 4) {
        auto* cubeEffect = dynamic_cast<Effect5_CubeScene*>(effects[4]);
        if (cubeEffect) return cubeEffect->camera;
    } else if (currentEffect == 5) {
        auto* phongEffect = dynamic_cast<Effect6_PhongSpotlight*>(effects[5]);
        if (phongEffect) return phongEffect->camera;
    } else if (currentEffect == 6) {
        auto* pbrEffect = dynamic_cast<Effect7_PBR*>(effects[6]);
        if (pbrEffect) return pbrEffect->camera;
    } else if (currentEffect == 7) {
        auto* shadowEffect = dynamic_cast<Effect8_Shadow*>(effects[7]);
        if (shadowEffect) return shadowEffect->camera;
    } else if (currentEffect == 8) {
        auto* gltfEffect = dynamic_cast<Effect10_GltfModel*>(effects[8]);
        if (gltfEffect) return gltfEffect->camera;
    } else if (currentEffect == 9) {
        auto* bloomEffect = dynamic_cast<Effect11_HdrBloom*>(effects[9]);
        if (bloomEffect) return bloomEffect->camera;
    }
    return nullptr;
}

// 保存 ImGui 的原始回调，用于回调链
GLFWkeyfun prevKeyCallback = nullptr;
GLFWcursorposfun prevCursorPosCallback = nullptr;
GLFWmousebuttonfun prevMouseButtonCallback = nullptr;
GLFWscrollfun prevScrollCallback = nullptr;

// 键盘回调（在 ImGui 回调之后调用）
void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (prevKeyCallback) prevKeyCallback(window, key, scancode, action, mods);
    if (ImGui::GetIO().WantCaptureKeyboard) return;

    if (action == GLFW_PRESS) {
        if (key == GLFW_KEY_ESCAPE) {
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        } else if (key >= GLFW_KEY_1 && key <= GLFW_KEY_9) {
            switchEffect(key - GLFW_KEY_1);
        }
    }
}

// 鼠标移动回调
void cursorPosCallback(GLFWwindow* window, double xpos, double ypos) {
    if (prevCursorPosCallback) prevCursorPosCallback(window, xpos, ypos);

    if ((currentEffect != 4 && currentEffect != 5 && currentEffect != 6 && currentEffect != 7 && currentEffect != 8 && currentEffect != 9) || !leftMouseDown) return;
    if (ImGui::GetIO().WantCaptureMouse) return;

    Camera* camera = getActiveCamera();
    if (!camera) return;

    if (firstMouse) {
        lastMouseX = (float)xpos;
        lastMouseY = (float)ypos;
        firstMouse = false;
    }

    float xoffset = (float)xpos - lastMouseX;
    float yoffset = lastMouseY - (float)ypos;
    lastMouseX = (float)xpos;
    lastMouseY = (float)ypos;

    camera->processMouseMovement(xoffset, yoffset);
}

// 鼠标按键回调
void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    if (prevMouseButtonCallback) prevMouseButtonCallback(window, button, action, mods);

    if (button == GLFW_MOUSE_BUTTON_LEFT && (currentEffect == 4 || currentEffect == 5 || currentEffect == 6 || currentEffect == 7 || currentEffect == 8 || currentEffect == 9)) {
        if (ImGui::GetIO().WantCaptureMouse) return;
        if (action == GLFW_PRESS) {
            leftMouseDown = true;
            firstMouse = true;
        } else if (action == GLFW_RELEASE) {
            leftMouseDown = false;
        }
    }
}

// 鼠标滚轮回调
void scrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
    if (prevScrollCallback) prevScrollCallback(window, xoffset, yoffset);

    if (currentEffect != 4 && currentEffect != 5 && currentEffect != 6 && currentEffect != 7 && currentEffect != 8 && currentEffect != 9) return;
    if (ImGui::GetIO().WantCaptureMouse) return;

    Camera* camera = getActiveCamera();
    if (!camera) return;

    camera->processMouseScroll((float)yoffset);
}

// 处理 WASD 持续按键
void processContinuousInput(GLFWwindow* window) {
    if (currentEffect != 4 && currentEffect != 5 && currentEffect != 6 && currentEffect != 7 && currentEffect != 8 && currentEffect != 9) return;

    Camera* camera = getActiveCamera();
    if (!camera) return;

    if (leftMouseDown) {
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
            camera->processKeyboard(FORWARD, deltaTime);
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
            camera->processKeyboard(BACKWARD, deltaTime);
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
            camera->processKeyboard(LEFT, deltaTime);
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
            camera->processKeyboard(RIGHT, deltaTime);
    } else {
        float velocity = camera->MovementSpeed * deltaTime;
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
            camera->Position += vec3(0.0f, 1.0f, 0.0f) * velocity;
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
            camera->Position -= vec3(0.0f, 1.0f, 0.0f) * velocity;
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
            camera->Position -= camera->Right * velocity;
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
            camera->Position += camera->Right * velocity;
    }
}

// 绘制 ImGui 左侧面板
void renderImGuiPanel(int viewportWidth, int viewportHeight) {
    // 左侧面板：固定位置和大小
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2(PANEL_WIDTH, WINDOW_HEIGHT));

    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::Begin("OpenGL Demo", nullptr, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);

    // 标题
    ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "OpenGL Teaching Demo");
    ImGui::Separator();
    ImGui::Spacing();

    // 效果选择按钮
    ImGui::Text("Select Effect:");
    ImGui::Spacing();

    for (int i = 0; i < EFFECT_COUNT; i++) {
        bool isSelected = (currentEffect == i);

        if (isSelected) {
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.5f, 0.8f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.3f, 0.6f, 0.9f, 1.0f));
            ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.15f, 0.4f, 0.7f, 1.0f));
        }

        if (ImGui::Button(effects[i]->name(), ImVec2(PANEL_WIDTH - 30, 30))) {
            switchEffect(i);
        }

        if (isSelected) {
            ImGui::PopStyleColor(3);
        }
    }

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    // 当前效果说明
    ImGui::TextColored(ImVec4(1.0f, 0.9f, 0.3f, 1.0f), "Current Effect:");
    ImGui::Spacing();
    ImGui::PushTextWrapPos(PANEL_WIDTH - 20);
    ImGui::TextWrapped("%s", effects[currentEffect]->description());
    ImGui::PopTextWrapPos();

    // 效果5/6/7 额外信息
    if (currentEffect == 4 || currentEffect == 5 || currentEffect == 6 || currentEffect == 7 || currentEffect == 8 || currentEffect == 9) {
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        Camera* camera = getActiveCamera();
        if (camera) {
            ImGui::TextColored(ImVec4(0.5f, 1.0f, 0.5f, 1.0f), "Camera Info:");
            ImGui::Text("  Pos: (%.1f, %.1f, %.1f)", camera->Position.x, camera->Position.y, camera->Position.z);
            ImGui::Text("  Yaw: %.1f  Pitch: %.1f", camera->Yaw, camera->Pitch);
            ImGui::Text("  FOV: %.1f", camera->Fov);
            ImGui::TextColored(leftMouseDown ? ImVec4(1.0f, 0.5f, 0.5f, 1.0f) : ImVec4(0.6f, 0.6f, 0.6f, 1.0f),
                "  Mode: %s", leftMouseDown ? "Horizontal (LMB held)" : "Vertical (LMB free)");
        }
    }

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    // 效果8 额外控制：光源类型切换 + depth bias 滑块
    if (currentEffect == 7) {
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        auto* shadowEffect = dynamic_cast<Effect8_Shadow*>(effects[7]);
        if (shadowEffect) {
            ImGui::TextColored(ImVec4(1.0f, 0.7f, 0.3f, 1.0f), "Light Type:");
            const char* lightNames[] = { "Directional", "Spotlight", "Point Light" };
            for (int i = 0; i < 3; i++) {
                bool isSelected = (shadowEffect->lightType == i);
                if (isSelected) {
                    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.5f, 0.8f, 1.0f));
                    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.3f, 0.6f, 0.9f, 1.0f));
                    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.15f, 0.4f, 0.7f, 1.0f));
                }
                if (ImGui::Button(lightNames[i], ImVec2(PANEL_WIDTH - 30, 25))) {
                    shadowEffect->lightType = i;
                }
                if (isSelected) ImGui::PopStyleColor(3);
            }

            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();

            ImGui::TextColored(ImVec4(1.0f, 0.7f, 0.3f, 1.0f), "Depth Bias:");
            ImGui::SliderFloat("##depthbias", &shadowEffect->depthBias, 0.0f, 0.1f, "%.4f");
            ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1.0f),
                "  Small bias -> Shadow acne\n"
                "  Large bias -> Peter Panning");

            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();

            ImGui::TextColored(ImVec4(1.0f, 0.7f, 0.3f, 1.0f), "PCF Range:");
            const char* pcfNames[] = { "No PCF", "3x3", "5x5", "7x7" };
            for (int i = 0; i < 4; i++) {
                bool isSelected = (shadowEffect->pcfRange == i);
                if (isSelected) {
                    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.5f, 0.8f, 1.0f));
                    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.3f, 0.6f, 0.9f, 1.0f));
                    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.15f, 0.4f, 0.7f, 1.0f));
                }
                if (ImGui::Button(pcfNames[i], ImVec2((PANEL_WIDTH - 40) / 4, 25))) {
                    shadowEffect->pcfRange = i;
                }
                if (i < 3) ImGui::SameLine();
                if (isSelected) ImGui::PopStyleColor(3);
            }
            ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1.0f),
                "  No PCF -> Hard shadow edges\n"
                "  Larger range -> Softer edges");
        }
    }

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    // Effect 10: HDR Bloom 控制
    if (currentEffect == 9) {
        auto* bloomEffect = dynamic_cast<Effect11_HdrBloom*>(effects[9]);
        if (bloomEffect) {
            ImGui::Spacing();
            ImGui::Separator();
            ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.2f, 1.0f), "HDR Bloom Controls:");
            ImGui::Checkbox("Enable Bloom", &bloomEffect->bloomEnabled);
            ImGui::SliderFloat("Light Intensity", &bloomEffect->lightIntensity, 0.5f, 200.0f);
            if (bloomEffect->bloomEnabled) {
                ImGui::SliderFloat("Bloom Threshold", &bloomEffect->bloomThreshold, 0.3f, 3.0f);
                ImGui::SliderFloat("Bloom Strength",  &bloomEffect->bloomStrength,  0.0f, 3.0f);
            }
            ImGui::SliderFloat("Exposure",        &bloomEffect->exposure,       0.1f, 5.0f);
            ImGui::Separator();
            ImGui::TextColored(ImVec4(1,1,0,1), bloomEffect->bloomEnabled
                ? "4-Pass: Geo->BrightPass->Blur->Composite"
                : "2-Pass: Geo->Composite (no bloom)");
        }
    }

    ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1.0f), "Shortcuts: 1-9 switch, ESC quit");

    ImGui::End();
    ImGui::PopStyleVar();
}

int main() {
    // 初始化 GLFW
    if (!glfwInit()) {
        std::cerr << "ERROR: Failed to initialize GLFW" << std::endl;
        return -1;
    }

    // 设置 OpenGL 版本为 3.3 Core Profile
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // 创建窗口（加大尺寸）
    GLFWwindow* window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "OpenGL Teaching Demo", nullptr, nullptr);
    if (!window) {
        std::cerr << "ERROR: Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    // 初始化 GLEW
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        std::cerr << "ERROR: Failed to initialize GLEW" << std::endl;
        glfwTerminate();
        return -1;
    }

    // 打印 OpenGL 版本信息
    std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
    std::cout << "GLSL Version: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << std::endl;

    // 初始化 ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    ImGui::StyleColorsDark();

    const char* glsl_version = "#version 330";
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);

    // 保存 ImGui 注册的回调，然后设置我们的回调（形成回调链）
    prevKeyCallback = glfwSetKeyCallback(window, keyCallback);
    prevCursorPosCallback = glfwSetCursorPosCallback(window, cursorPosCallback);
    prevMouseButtonCallback = glfwSetMouseButtonCallback(window, mouseButtonCallback);
    prevScrollCallback = glfwSetScrollCallback(window, scrollCallback);

    // 创建效果实例
    effects.push_back(new Effect1_Points());
    effects.push_back(new Effect2_Triangle());
    effects.push_back(new Effect3_VertexColor());
    effects.push_back(new Effect4_DepthTest());
    effects.push_back(new Effect5_CubeScene());
    effects.push_back(new Effect6_PhongSpotlight());
    effects.push_back(new Effect7_PBR());
    effects.push_back(new Effect8_Shadow());
    effects.push_back(new Effect10_GltfModel());
    effects.push_back(new Effect11_HdrBloom());

    // 初始化第一个效果
    effects[0]->setup();

    // 设置背景色
    glClearColor(0.2f, 0.2f, 0.2f, 1.0f);

    // 渲染循环
    while (!glfwWindowShouldClose(window)) {
        // 计算 deltaTime
        float currentFrame = (float)glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // 处理事件
        glfwPollEvents();

        // 处理持续按键输入
        processContinuousInput(window);

        // ImGui 新帧
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // 计算右侧渲染区域
        int viewportX = PANEL_WIDTH;
        int viewportY = 0;
        int viewportWidth = WINDOW_WIDTH - PANEL_WIDTH;
        int viewportHeight = WINDOW_HEIGHT;

        // === 第一步：在右侧区域绘制 3D 效果 ===
        glViewport(viewportX, viewportY, viewportWidth, viewportHeight);
        glScissor(viewportX, viewportY, viewportWidth, viewportHeight);
        glEnable(GL_SCISSOR_TEST);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // 非3D效果时禁用深度测试（Effect11_HdrBloom 自己管理深度测试，也要在外面 disable）
        if (currentEffect != 3 && currentEffect != 4 && currentEffect != 5 && currentEffect != 6 && currentEffect != 7 && currentEffect != 8) {
            glDisable(GL_DEPTH_TEST);
        }

        effects[currentEffect]->draw();

        glDisable(GL_SCISSOR_TEST);

        // === 第二步：全窗口绘制 ImGui ===
        glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
        renderImGuiPanel(viewportWidth, viewportHeight);
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        // 交换缓冲区
        glfwSwapBuffers(window);
    }

    // 清理 ImGui
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    // 清理效果资源
    for (auto* effect : effects) {
        delete effect;
    }
    effects.clear();

    glfwDestroyWindow(window);
    glfwTerminate();

    std::cout << "\nProgram exited." << std::endl;
    return 0;
}