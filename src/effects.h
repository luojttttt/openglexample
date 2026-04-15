#ifndef EFFECTS_H
#define EFFECTS_H

#include "gltf_loader.h"

#include <GL/glew.h>
#include "imgui.h"
#include <iostream>
#include <cstdio>
#include "shader.h"
#include "math_utils.h"
#include "camera.h"
#include "texture_loader.h"
#include "obj_loader.h"

// ============================================================
// 效果接口结构
// ============================================================
struct Effect {
    bool initialized = false;
    virtual void setup() = 0;
    virtual void draw() = 0;
    virtual const char* name() const = 0;
    virtual const char* description() const = 0;
    virtual ~Effect() = default;
};

// ============================================================
// 效果1：三个点 (GL_POINTS)
// 展示最基础的图元类�?—�?�?
// ============================================================
struct Effect1_Points : public Effect {
    GLuint VAO, VBO;
    Shader* shader;

    void setup() override {
        if (initialized) return;
        // 三个点的位置
        float vertices[] = {
            -0.5f, -0.5f,  // 左下
             0.5f, -0.5f,  // 右下
             0.0f,  0.5f   // �?
        };

        shader = Shader::fromFile("shaders/effect1/vert.glsl", "shaders/effect1/frag.glsl");

        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);

        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);

        glBindVertexArray(0);

        initialized = true;
        std::cout << "[Effect1] Three Points" << std::endl;
    }

    void draw() override {
        shader->use();
        glBindVertexArray(VAO);
        glDrawArrays(GL_POINTS, 0, 3);
        glBindVertexArray(0);
    }

    const char* name() const override { return "1. Three Points (GL_POINTS)"; }
    const char* description() const override {
        return "Draws three white points using GL_POINTS primitive.\n"
               "Point size is set to 10 pixels via gl_PointSize.\n"
               "Positions: (-0.5, -0.5), (0.5, -0.5), (0.0, 0.5)\n\n"
               "Key concept: GL_POINTS is the simplest primitive type.\n"
               "Each vertex is rendered as a single point on screen.";
    }

    ~Effect1_Points() override {
        if (initialized) {
            delete shader;
            glDeleteVertexArrays(1, &VAO);
            glDeleteBuffers(1, &VBO);
        }
    }
};

// ============================================================
// 效果2：一个三角形 (GL_TRIANGLES)
// 展示三角形图元的绘制
// ============================================================
struct Effect2_Triangle : public Effect {
    GLuint VAO, VBO;
    Shader* shader;

    void setup() override {
        if (initialized) return;
        float vertices[] = {
            -0.5f, -0.5f,  // 左下
             0.5f, -0.5f,  // 右下
             0.0f,  0.5f   // �?
        };

        shader = Shader::fromFile("shaders/effect2/vert.glsl", "shaders/effect2/frag.glsl");

        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);

        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);

        glBindVertexArray(0);

        initialized = true;
        std::cout << "[效果2] 一个三角形 - 使用 GL_TRIANGLES 图元" << std::endl;
    }

    void draw() override {
        shader->use();
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        glBindVertexArray(0);
    }

    const char* name() const override { return "2. Triangle (GL_TRIANGLES)"; }
    const char* description() const override {
        return "Draws a white filled triangle using GL_TRIANGLES primitive.\n"
               "Vertices: (-0.5, -0.5), (0.5, -0.5), (0.0, 0.5)\n\n"
               "Key concept: GL_TRIANGLES takes every 3 vertices\n"
               "and renders a filled triangle. This is the most\n"
               "commonly used primitive in OpenGL.";
    }

    ~Effect2_Triangle() override {
        if (initialized) {
            delete shader;
            glDeleteVertexArrays(1, &VAO);
            glDeleteBuffers(1, &VBO);
        }
    }
};

// ============================================================
// 效果3：顶点颜色插�?
// 三个顶点分别赋予红、绿、蓝颜色，展示顶点属性和插�?
// ============================================================
struct Effect3_VertexColor : public Effect {
    GLuint VAO, VBO;
    Shader* shader;

    void setup() override {
        if (initialized) return;
        // 位置(x,y) + 颜色(r,g,b)
        float vertices[] = {
            // 位置          // 颜色
            -0.5f, -0.5f,   1.0f, 0.0f, 0.0f,  // 左下 - 红色
             0.5f, -0.5f,   0.0f, 1.0f, 0.0f,  // 右下 - 绿色
             0.0f,  0.5f,   0.0f, 0.0f, 1.0f   // �?  - 蓝色
        };

        shader = Shader::fromFile("shaders/effect3/vert.glsl", "shaders/effect3/frag.glsl");

        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);

        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        // 位置属�?
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        // 颜色属�?
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(2 * sizeof(float)));
        glEnableVertexAttribArray(1);

        glBindVertexArray(0);

        initialized = true;
        std::cout << "[效果3] 顶点颜色插�?- �?1,0,0) �?0,1,0) �?0,0,1)" << std::endl;
    }

    void draw() override {
        shader->use();
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        glBindVertexArray(0);
    }

    const char* name() const override { return "3. Vertex Color Interpolation"; }
    const char* description() const override {
        return "Each vertex has a different color attribute:\n"
               "  Red (1,0,0), Green (0,1,0), Blue (0,0,1)\n\n"
               "Key concept: Vertex attributes (like color) are\n"
               "interpolated across the triangle surface by the\n"
               "rasterizer. The fragment shader receives the\n"
               "interpolated value, creating smooth color gradients.\n\n"
               "This is how vertex attributes flow through the pipeline:\n"
               "Vertex Shader -> Rasterization (interpolation) -> Fragment Shader";
    }

    ~Effect3_VertexColor() override {
        if (initialized) {
            delete shader;
            glDeleteVertexArrays(1, &VAO);
            glDeleteBuffers(1, &VBO);
        }
    }
};

// ============================================================
// 效果4：深度测�?(Depth Test)
// 两个部分重叠的三角形，演示深度缓冲和深度测试
// ============================================================
struct Effect4_DepthTest : public Effect {
    GLuint VAO, VBO;
    Shader* shader;

    void setup() override {
        if (initialized) return;
        // 两个三角形，部分重叠
        // 第一个三角形：黄色，z=0.0
        // 第二个三角形：青色，z=-0.5（更靠近观察者）
        float vertices[] = {
            // 第一个三角形（黄色）- z=0.0
            -0.5f, -0.5f,  0.0f,   1.0f, 1.0f, 0.0f,
             0.5f, -0.5f,  0.0f,   1.0f, 1.0f, 0.0f,
             0.5f,  0.5f,  0.0f,   1.0f, 1.0f, 0.0f,
            // 第二个三角形（青色）- z=-0.5
            -0.3f,  0.0f, -0.5f,   0.0f, 1.0f, 1.0f,
            -0.3f, -0.8f, -0.5f,   0.0f, 1.0f, 1.0f,
             0.7f,  0.0f, -0.5f,   0.0f, 1.0f, 1.0f,
        };

        shader = Shader::fromFile("shaders/effect4/vert.glsl", "shaders/effect4/frag.glsl");

        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);

        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        // 位置属�?(现在包含 z 坐标)
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        // 颜色属�?
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);

        glBindVertexArray(0);

        initialized = true;
        std::cout << "[Effect4] Depth Test" << std::endl;
    }

    void draw() override {
        glEnable(GL_DEPTH_TEST);
        shader->use();
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);
        // 注意：深度测试在 main.cpp 的渲染循环中会在每帧开始时通过 glClear 清除深度缓冲
    }

    const char* name() const override { return "4. Depth Test"; }
    const char* description() const override {
        return "Two overlapping triangles with different depth values:\n"
               "  Yellow triangle: z = 0.0 (farther)\n"
               "  Cyan triangle:   z = -0.5 (closer)\n\n"
               "Key concept: When GL_DEPTH_TEST is enabled,\n"
               "OpenGL compares each fragment's depth value.\n"
               "Fragments with smaller depth (closer to camera)\n"
               "pass the test and overwrite farther fragments.\n\n"
               "The cyan triangle occludes the yellow one\n"
               "in the overlapping region because it has\n"
               "a smaller z value (closer to the viewer).";
    }

    ~Effect4_DepthTest() override {
        if (initialized) {
            delete shader;
            glDeleteVertexArrays(1, &VAO);
            glDeleteBuffers(1, &VBO);
        }
    }
};

// ============================================================
// 效果5�?D 立方�?+ 摄像机控�?
// 展示 MVP 变换、透视投影、摄像机系统
// ============================================================
struct Effect5_CubeScene : public Effect {
    GLuint VAO, VBO;
    Shader* shader;
    Camera* camera;
    float rotationAngle;

    void setup() override {
        if (initialized) return;
        // 立方体顶点数据：位置(x,y,z) + 颜色(r,g,b)
        // 6 �?× 2 三角�?× 3 顶点 = 36 顶点
        float vertices[] = {
            // 前面 (红色)
            -0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f,
             0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f,
             0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f,
             0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f,
            -0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f,
            -0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f,
            // 后面 (绿色)
            -0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 0.0f,
            -0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 0.0f,
             0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 0.0f,
             0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 0.0f,
             0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 0.0f,
            -0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 0.0f,
            // 上面 (蓝色)
            -0.5f,  0.5f, -0.5f,  0.0f, 0.0f, 1.0f,
            -0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f,
             0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f,
             0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f,
             0.5f,  0.5f, -0.5f,  0.0f, 0.0f, 1.0f,
            -0.5f,  0.5f, -0.5f,  0.0f, 0.0f, 1.0f,
            // 下面 (黄色)
            -0.5f, -0.5f, -0.5f,  1.0f, 1.0f, 0.0f,
             0.5f, -0.5f, -0.5f,  1.0f, 1.0f, 0.0f,
             0.5f, -0.5f,  0.5f,  1.0f, 1.0f, 0.0f,
             0.5f, -0.5f,  0.5f,  1.0f, 1.0f, 0.0f,
            -0.5f, -0.5f,  0.5f,  1.0f, 1.0f, 0.0f,
            -0.5f, -0.5f, -0.5f,  1.0f, 1.0f, 0.0f,
            // 右面 (青色)
             0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 1.0f,
             0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 1.0f,
             0.5f,  0.5f,  0.5f,  0.0f, 1.0f, 1.0f,
             0.5f,  0.5f,  0.5f,  0.0f, 1.0f, 1.0f,
             0.5f, -0.5f,  0.5f,  0.0f, 1.0f, 1.0f,
             0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 1.0f,
            // 左面 (品红)
            -0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 1.0f,
            -0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 1.0f,
            -0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 1.0f,
            -0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 1.0f,
            -0.5f,  0.5f, -0.5f,  1.0f, 0.0f, 1.0f,
            -0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 1.0f,
        };

        // MVP 着色器
        shader = Shader::fromFile("shaders/effect5/vert.glsl", "shaders/effect5/frag.glsl");

        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);

        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        // 位置属�?
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        // 颜色属�?
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);

        glBindVertexArray(0);

        // 初始化摄像机
        camera = new Camera(vec3(0.0f, 0.0f, 3.0f));
        rotationAngle = 0.0f;

        initialized = true;
        std::cout << "[Effect5] 3D Cube + Camera - MVP transformation demo" << std::endl;
    }

    void draw() override {
        glEnable(GL_DEPTH_TEST);

        shader->use();

        // Model 矩阵：立方体缓慢旋转
        rotationAngle += 0.5f;
        mat4 model;
        model = rotateY(model, rotationAngle);
        model = rotateX(model, rotationAngle * 0.3f);

        // View 矩阵：从摄像机获�?
        mat4 view = camera->getViewMatrix();

        // Projection 矩阵：透视投影
        mat4 proj = perspective(camera->Fov, 800.0f / 700.0f, 0.1f, 100.0f);

        // 设置 uniform
        shader->setMat4("model", model.data());
        shader->setMat4("view", view.data());
        shader->setMat4("projection", proj.data());

        // 绘制立方�?
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        glBindVertexArray(0);
    }

    const char* name() const override { return "5. 3D Cube + Camera (MVP)"; }
    const char* description() const override {
        return "A 3D cube with different colors on each face,\n"
               "rendered using MVP (Model-View-Projection)\n"
               "matrix transformation.\n\n"
               "Controls:\n"
               "  Hold LMB + Mouse - Look around\n"
               "  Hold LMB + WASD - Horizontal move\n"
               "  Release LMB + W/S - Up/Down (Y-axis)\n"
               "  Release LMB + A/D - Left/Right\n"
               "  Scroll - Zoom (adjust FOV)\n\n"
               "Key concepts:\n"
               "  Model matrix: Object transform (rotation)\n"
               "  View matrix: Camera transform (lookAt)\n"
               "  Projection matrix: Perspective (FOV)\n"
               "  Final = Projection * View * Model * Vertex\n\n"
               "Coordinate system: Y-axis is UP";
    }

    ~Effect5_CubeScene() override {
        if (initialized) {
            delete shader;
            delete camera;
            glDeleteVertexArrays(1, &VAO);
            glDeleteBuffers(1, &VBO);
        }
    }
};

// ============================================================
// 效果6：冯氏光照模�?+ 聚光�?
// 展示 Ambient + Diffuse + Specular 光照分量
// ============================================================
struct Effect6_PhongSpotlight : public Effect {
    GLuint VAO, VBO;
    Shader* shader;
    Camera* camera;
    float rotationAngle;

    void setup() override {
        if (initialized) return;
        // 立方体顶点数据：位置(x,y,z) + 法线(nx,ny,nz)
        float vertices[] = {
            // 前面 (法线指向 +Z)
            -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
             0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
             0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
             0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
            -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
            -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
            // 后面 (法线指向 -Z)
            -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
            -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
             0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
             0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
             0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
            -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
            // 上面 (法线指向 +Y)
            -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
            -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
             0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
             0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
             0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
            -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
            // 下面 (法线指向 -Y)
            -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
             0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
             0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
             0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
            -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
            -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
            // 右面 (法线指向 +X)
             0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
             0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
             0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
             0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
             0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
             0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
            // 左面 (法线指向 -X)
            -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
            -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
            -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
            -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
            -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
            -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
        };

        // 冯氏光照 + 聚光灯着色器
        shader = Shader::fromFile("shaders/effect6/vert.glsl", "shaders/effect6/frag.glsl");

        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);

        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        // 位置属�?
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        // 法线属�?
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);

        glBindVertexArray(0);

        // 初始化摄像机
        camera = new Camera(vec3(0.0f, 0.0f, 3.0f));
        rotationAngle = 0.0f;

        initialized = true;
        std::cout << "[Effect6] Phong Lighting + Spotlight" << std::endl;
    }

    void draw() override {
        glEnable(GL_DEPTH_TEST);

        shader->use();

        // Model 矩阵：立方体缓慢旋转
        rotationAngle += 0.5f;
        mat4 model;
        model = rotateY(model, rotationAngle);
        model = rotateX(model, rotationAngle * 0.3f);

        // View 矩阵
        mat4 view = camera->getViewMatrix();

        // Projection 矩阵（宽高比基于右侧渲染区域�?
        mat4 proj = perspective(camera->Fov, 800.0f / 700.0f, 0.1f, 100.0f);

        // 设置 MVP uniform
        shader->setMat4("model", model.data());
        shader->setMat4("view", view.data());
        shader->setMat4("projection", proj.data());

        // 设置光照 uniform
        // 聚光灯固定在场景中，朝向原点
        vec3 spotPos(2.0f, 4.0f, 2.0f);
        vec3 spotTarget(0.0f, 0.0f, 0.0f);
        vec3 spotDir = (spotTarget - spotPos).normalized();
        glUniform3f(glGetUniformLocation(shader->Program, "lightPos"),
            spotPos.x, spotPos.y, spotPos.z);
        glUniform3f(glGetUniformLocation(shader->Program, "lightDir"),
            spotDir.x, spotDir.y, spotDir.z);
        glUniform3f(glGetUniformLocation(shader->Program, "viewPos"),
            camera->Position.x, camera->Position.y, camera->Position.z);

        // 光源颜色和物体颜�?
        glUniform3f(glGetUniformLocation(shader->Program, "lightColor"), 1.0f, 1.0f, 1.0f);
        glUniform3f(glGetUniformLocation(shader->Program, "objectColor"), 0.8f, 0.8f, 0.8f);

        // 聚光灯切角（余弦值）
        float cutOff = cosf(radians(12.5f));
        float outerCutOff = cosf(radians(17.5f));
        glUniform1f(glGetUniformLocation(shader->Program, "cutOff"), cutOff);
        glUniform1f(glGetUniformLocation(shader->Program, "outerCutOff"), outerCutOff);

        // 衰减参数
        glUniform1f(glGetUniformLocation(shader->Program, "constant"), 1.0f);
        glUniform1f(glGetUniformLocation(shader->Program, "linear"), 0.09f);
        glUniform1f(glGetUniformLocation(shader->Program, "quadratic"), 0.032f);

        // 绘制立方�?
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        glBindVertexArray(0);
    }

    const char* name() const override { return "6. Phong Lighting + Spotlight"; }
    const char* description() const override {
        return "Phong Lighting Model with a Spotlight.\n\n"
               "Three components of Phong lighting:\n"
               "  Ambient  - Constant base lighting\n"
               "  Diffuse  - Based on light-surface angle\n"
               "  Specular - Based on reflection direction\n\n"
               "Spotlight properties:\n"
               "  Position: Fixed at (2, 4, 2)\n"
               "  Direction: Toward origin (0,0,0)\n"
               "  Inner cutoff: 12.5 degrees\n"
               "  Outer cutoff: 17.5 degrees\n"
               "  Edge softness between inner/outer\n"
               "  Distance attenuation applied\n\n"
               "Controls: Same as Effect 5\n"
               "  Hold LMB + Mouse - Look around\n"
               "  Hold LMB + WASD - Horizontal move\n"
               "  Release LMB + W/S - Up/Down\n"
               "  Scroll - Zoom\n\n"
               "Formula:\n"
               "  Result = (Ambient + Diffuse + Specular)\n"
               "         * Attenuation * SpotIntensity\n"
               "         * ObjectColor";
    }

    ~Effect6_PhongSpotlight() override {
        if (initialized) {
            delete shader;
            delete camera;
            glDeleteVertexArrays(1, &VAO);
            glDeleteBuffers(1, &VBO);
        }
    }
};

// ============================================================
// 效果7：PBR 材质渲染
// Cook-Torrance BRDF + 金属�?粗糙度工作流
// ============================================================
struct Effect7_PBR : public Effect {
    GLuint VAO, VBO, EBO;
    Shader* shader;
    Camera* camera;
    float rotationAngle;
    int sphereIndexCount = 0;

    // PBR 纹理
    GLuint albedoMap, normalMap, metallicMap, roughnessMap, aoMap;

    void setup() override {
        if (initialized) return;
        // 程序化生�?UV 球体（半�?�?2×16分段�?
        // 每个顶点：位�?3) + 法线(3) + UV(2)
        const int X_SEGS = 64, Y_SEGS = 32;
        const float PI = 3.14159265359f;
        std::vector<float> vertices;
        std::vector<unsigned int> indices;

        for (int y = 0; y <= Y_SEGS; y++) {
            for (int x = 0; x <= X_SEGS; x++) {
                float xSeg = (float)x / X_SEGS;
                float ySeg = (float)y / Y_SEGS;
                float xPos = cosf(xSeg * 2.0f * PI) * sinf(ySeg * PI);
                float yPos = cosf(ySeg * PI);
                float zPos = sinf(xSeg * 2.0f * PI) * sinf(ySeg * PI);
                // 位置
                vertices.push_back(xPos);
                vertices.push_back(yPos);
                vertices.push_back(zPos);
                // 法线（球面上法线 == 位置的单位向量）
                vertices.push_back(xPos);
                vertices.push_back(yPos);
                vertices.push_back(zPos);
                // UV
                vertices.push_back(xSeg);
                vertices.push_back(ySeg);
            }
        }
        for (int y = 0; y < Y_SEGS; y++) {
            for (int x = 0; x < X_SEGS; x++) {
                indices.push_back((y + 1) * (X_SEGS + 1) + x);
                indices.push_back(y       * (X_SEGS + 1) + x);
                indices.push_back(y       * (X_SEGS + 1) + x + 1);
                indices.push_back((y + 1) * (X_SEGS + 1) + x);
                indices.push_back(y       * (X_SEGS + 1) + x + 1);
                indices.push_back((y + 1) * (X_SEGS + 1) + x + 1);
            }
        }
        sphereIndexCount = (int)indices.size();

        // PBR 着色器
        shader = Shader::fromFile("shaders/effect7/vert.glsl", "shaders/effect7/frag.glsl");

        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
        glGenBuffers(1, &EBO);

        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

        // 位置属�?
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        // 法线属�?
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);
        // 纹理坐标属�?
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
        glEnableVertexAttribArray(2);

        glBindVertexArray(0);

        // 加载 PBR 纹理（loadTexture 内部会自动尝�?res/�?./../res/ 等路径）
        albedoMap    = loadTexture("res/texture/albedo.png",    true);
        normalMap    = loadTexture("res/texture/normal.png");
        metallicMap  = loadTexture("res/texture/metallic.png");
        roughnessMap = loadTexture("res/texture/roughness.png");
        aoMap        = loadTexture("res/texture/ao.png");

        // 检查纹理是否加载成�?
        if (albedoMap == 0) std::cerr << "WARNING: Failed to load albedo texture!" << std::endl;
        if (normalMap == 0) std::cerr << "WARNING: Failed to load normal texture!" << std::endl;
        if (metallicMap == 0) std::cerr << "WARNING: Failed to load metallic texture!" << std::endl;
        if (roughnessMap == 0) std::cerr << "WARNING: Failed to load roughness texture!" << std::endl;
        if (aoMap == 0) std::cerr << "WARNING: Failed to load ao texture!" << std::endl;

        // 初始化摄像机
        camera = new Camera(vec3(0.0f, 0.0f, 3.0f));
        rotationAngle = 0.0f;

        initialized = true;
        std::cout << "[Effect7] PBR Material - Cook-Torrance BRDF" << std::endl;
    }

    void draw() override {
        glEnable(GL_DEPTH_TEST);

        shader->use();

        // Model 矩阵
        rotationAngle += 0.3f;
        mat4 model;
        model = rotateY(model, rotationAngle);
        model = rotateX(model, rotationAngle * 0.2f);

        // View 矩阵
        mat4 view = camera->getViewMatrix();

        // Projection 矩阵
        mat4 proj = perspective(camera->Fov, 800.0f / 600.0f, 0.1f, 100.0f);

        shader->setMat4("model", model.data());
        shader->setMat4("view", view.data());
        shader->setMat4("projection", proj.data());

        // 摄像机位�?
        glUniform3f(glGetUniformLocation(shader->Program, "camPos"),
            camera->Position.x, camera->Position.y, camera->Position.z);

        // 4 个点光源
        vec3 lightPositions[] = {
            vec3(0.0f, 0.0f, 5.0f),
            vec3(5.0f, 0.0f, 0.0f),
            vec3(-5.0f, 0.0f, 0.0f),
            vec3(0.0f, 5.0f, 0.0f),
        };
        vec3 lightColors[] = {
            vec3(300.0f, 300.0f, 300.0f),
            vec3(300.0f, 300.0f, 300.0f),
            vec3(300.0f, 300.0f, 300.0f),
            vec3(300.0f, 300.0f, 300.0f),
        };

        for (int i = 0; i < 4; i++) {
            char name[64];
            snprintf(name, sizeof(name), "lightPositions[%d]", i);
            glUniform3f(glGetUniformLocation(shader->Program, name),
                lightPositions[i].x, lightPositions[i].y, lightPositions[i].z);
            snprintf(name, sizeof(name), "lightColors[%d]", i);
            glUniform3f(glGetUniformLocation(shader->Program, name),
                lightColors[i].x, lightColors[i].y, lightColors[i].z);
        }

        // 绑定 PBR 纹理
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, albedoMap);
        glUniform1i(glGetUniformLocation(shader->Program, "albedoMap"), 0);

        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, normalMap);
        glUniform1i(glGetUniformLocation(shader->Program, "normalMap"), 1);

        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, metallicMap);
        glUniform1i(glGetUniformLocation(shader->Program, "metallicMap"), 2);

        glActiveTexture(GL_TEXTURE3);
        glBindTexture(GL_TEXTURE_2D, roughnessMap);
        glUniform1i(glGetUniformLocation(shader->Program, "roughnessMap"), 3);

        glActiveTexture(GL_TEXTURE4);
        glBindTexture(GL_TEXTURE_2D, aoMap);
        glUniform1i(glGetUniformLocation(shader->Program, "aoMap"), 4);

        // 绘制球体
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, sphereIndexCount, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
    }

    const char* name() const override { return "7. PBR Material (Cook-Torrance)"; }
    const char* description() const override {
        return "Physically Based Rendering with\n"
               "Cook-Torrance BRDF.\n\n"
               "Textures used:\n"
               "  albedo.png   - Base color\n"
               "  normal.png   - Surface detail normals\n"
               "  metallic.png - Metal vs dielectric\n"
               "  roughness.png- Surface micro-detail\n"
               "  ao.png       - Ambient occlusion\n\n"
               "BRDF Components:\n"
               "  NDF:  Trowbridge-Reitz GGX\n"
               "  Geo:  Schlick-GGX + Smith\n"
               "  Fres: Schlick approximation\n\n"
               "Key PBR principles:\n"
               "  Energy conservation\n"
               "  Microfacet theory\n"
               "  Metalness workflow\n"
               "  kD = (1-F) * (1-metallic)\n\n"
               "Controls: Same as Effect 5/6\n"
               "  Hold LMB + Mouse - Look around\n"
               "  Hold LMB + WASD - Horizontal move\n"
               "  Release LMB + W/S - Up/Down\n"
               "  Scroll - Zoom";
    }

    ~Effect7_PBR() override {
        if (initialized) {
            delete shader;
            delete camera;
            glDeleteVertexArrays(1, &VAO);
            glDeleteBuffers(1, &VBO);
            glDeleteBuffers(1, &EBO);
            glDeleteTextures(1, &albedoMap);
            glDeleteTextures(1, &normalMap);
            glDeleteTextures(1, &metallicMap);
            glDeleteTextures(1, &roughnessMap);
            glDeleteTextures(1, &aoMap);
        }
    }
};

// ============================================================
// 效果8：阴影映�?(Shadow Mapping)
// 支持方向光、聚光灯、点光源三种阴影
// Depth bias 可调�?
// ============================================================

// 光源类型枚举
enum LightType {
    LIGHT_DIRECTIONAL = 0,
    LIGHT_SPOTLIGHT = 1,
    LIGHT_POINT = 2
};

struct Effect8_Shadow : public Effect {
    // 球体
    GLuint sphereVAO, sphereVBO;
    int sphereVertexCount;

    // 平面
    GLuint planeVAO, planeVBO;

    // 阴影贴图
    GLuint depthMapFBO;
    GLuint depthMap;
    const unsigned int SHADOW_WIDTH = 512;
    const unsigned int SHADOW_HEIGHT = 512;

    // 点光源阴影（立方体贴图）
    GLuint pointDepthMapFBO;
    GLuint pointDepthCubemap;

    // 着色器
    Shader* depthShader;       // 方向�?聚光灯深度着色器
    Shader* pointDepthShader;  // 点光源深度着色器（几何着色器�?
    Shader* pbrShader;         // PBR 渲染着色器（无贴图�?

    // 摄像�?
    Camera* camera;

    // 光源参数
    int lightType;  // 0=方向�? 1=聚光�? 2=点光�?
    vec3 lightPos;
    vec3 lightDir;
    float depthBias;
    int pcfRange;       // PCF 采样范围: 0=无PCF, 1=3x3, 2=5x5, 3=7x7
    float lightNear;
    float lightFar;

    void setup() override {
        if (initialized) return;
        // ---- 创建球体 ----
        createSphere(0.5f, 32, 32);

        // ---- 创建平面 ----
        createPlane();

        // ---- 创建阴影贴图 FBO ----
        createShadowMap();

        // ---- 创建点光源立方体贴图 FBO ----
        createPointShadowMap();

        // ---- 编译着色器 ----
        createShaders();

        // ---- 初始化参�?----
        camera = new Camera(vec3(0.0f, 3.0f, 5.0f));
        lightType = LIGHT_DIRECTIONAL;
        lightPos = vec3(-1.0f, 4.0f, 2.0f);
        lightDir = vec3(0.2f, -1.0f, -0.4f);  // 从光源指向场景中�?
        depthBias = 0.005f;
        pcfRange = 1;  // 默认 3x3 PCF
        lightNear = 1.0f;
        lightFar = 25.0f;

        initialized = true;
        std::cout << "[Effect8] Shadow Mapping" << std::endl;
    }

    void createSphere(float radius, int stacks, int slices) {
        std::vector<float> vertices;
        for (int i = 0; i <= stacks; ++i) {
            float phi = PI * (float)i / (float)stacks;
            for (int j = 0; j <= slices; ++j) {
                float theta = 2.0f * PI * (float)j / (float)slices;

                float x = radius * sinf(phi) * cosf(theta);
                float y = radius * cosf(phi);
                float z = radius * sinf(phi) * sinf(theta);

                float nx = sinf(phi) * cosf(theta);
                float ny = cosf(phi);
                float nz = sinf(phi) * sinf(theta);

                // 位置 + 法线
                vertices.push_back(x); vertices.push_back(y); vertices.push_back(z);
                vertices.push_back(nx); vertices.push_back(ny); vertices.push_back(nz);
            }
        }

        std::vector<float> meshVertices;
        for (int i = 0; i < stacks; ++i) {
            for (int j = 0; j < slices; ++j) {
                int row1 = i * (slices + 1) + j;
                int row2 = (i + 1) * (slices + 1) + j;

                // 三角�?
                for (int k = 0; k < 6; k++) meshVertices.push_back(vertices[row1 * 6 + k]);
                for (int k = 0; k < 6; k++) meshVertices.push_back(vertices[row2 * 6 + k]);
                for (int k = 0; k < 6; k++) meshVertices.push_back(vertices[(row2 + 1) * 6 + k]);
                // 三角�?
                for (int k = 0; k < 6; k++) meshVertices.push_back(vertices[row1 * 6 + k]);
                for (int k = 0; k < 6; k++) meshVertices.push_back(vertices[(row2 + 1) * 6 + k]);
                for (int k = 0; k < 6; k++) meshVertices.push_back(vertices[(row1 + 1) * 6 + k]);
            }
        }

        sphereVertexCount = (int)meshVertices.size() / 6;

        glGenVertexArrays(1, &sphereVAO);
        glGenBuffers(1, &sphereVBO);
        glBindVertexArray(sphereVAO);
        glBindBuffer(GL_ARRAY_BUFFER, sphereVBO);
        glBufferData(GL_ARRAY_BUFFER, meshVertices.size() * sizeof(float), meshVertices.data(), GL_STATIC_DRAW);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);
        glBindVertexArray(0);
    }

    void createPlane() {
        // 大平面（y=0），位置 + 法线
        float vertices[] = {
            -5.0f, 0.0f, -5.0f,  0.0f, 1.0f, 0.0f,
             5.0f, 0.0f, -5.0f,  0.0f, 1.0f, 0.0f,
             5.0f, 0.0f,  5.0f,  0.0f, 1.0f, 0.0f,
             5.0f, 0.0f,  5.0f,  0.0f, 1.0f, 0.0f,
            -5.0f, 0.0f,  5.0f,  0.0f, 1.0f, 0.0f,
            -5.0f, 0.0f, -5.0f,  0.0f, 1.0f, 0.0f,
        };

        glGenVertexArrays(1, &planeVAO);
        glGenBuffers(1, &planeVBO);
        glBindVertexArray(planeVAO);
        glBindBuffer(GL_ARRAY_BUFFER, planeVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);
        glBindVertexArray(0);
    }

    void createShadowMap() {
        glGenFramebuffers(1, &depthMapFBO);

        glGenTextures(1, &depthMap);
        glBindTexture(GL_TEXTURE_2D, depthMap);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, SHADOW_WIDTH, SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
        float borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
        glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

        glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthMap, 0);
        glDrawBuffer(GL_NONE);
        glReadBuffer(GL_NONE);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    void createPointShadowMap() {
        glGenFramebuffers(1, &pointDepthMapFBO);

        glGenTextures(1, &pointDepthCubemap);
        glBindTexture(GL_TEXTURE_CUBE_MAP, pointDepthCubemap);
        for (unsigned int i = 0; i < 6; ++i) {
            glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_DEPTH_COMPONENT,
                SHADOW_WIDTH, SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
        }
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

        glBindFramebuffer(GL_FRAMEBUFFER, pointDepthMapFBO);
        glFramebufferTexture(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, pointDepthCubemap, 0);
        glDrawBuffer(GL_NONE);
        glReadBuffer(GL_NONE);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }

    void createShaders() {
        // 方向�?聚光灯深度着色器
        depthShader = Shader::fromFile("shaders/effect8/depth_vert.glsl", "shaders/effect8/depth_frag.glsl");
        pointDepthShader = Shader::fromFile("shaders/effect8/point_depth_vert.glsl", "shaders/effect8/point_depth_frag.glsl", "shaders/effect8/point_depth_geom.glsl");
        pbrShader = Shader::fromFile("shaders/effect8/pbr_vert.glsl", "shaders/effect8/pbr_frag.glsl");
    }

    // 辅助：编译单个着色器
    static GLuint compileShaderGL(GLenum type, const char* source) {
        GLuint shader = glCreateShader(type);
        glShaderSource(shader, 1, &source, nullptr);
        glCompileShader(shader);
        GLint success;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            char infoLog[512];
            glGetShaderInfoLog(shader, 512, nullptr, infoLog);
            std::cerr << "ERROR::SHADER::COMPILATION_FAILED\n" << infoLog << std::endl;
        }
        return shader;
    }

    // 计算 light space 矩阵
    mat4 getLightSpaceMatrix() {
        if (lightType == LIGHT_DIRECTIONAL) {
            mat4 lightView = lookAt(lightPos, vec3(0.0f, 0.0f, 0.0f), vec3(0.0f, 1.0f, 0.0f));
            // 方向光用正交投影
            float left = -5.0f, right = 5.0f, bottom = -5.0f, top = 5.0f;
            mat4 ortho;
            memset(ortho.m, 0, sizeof(ortho.m));
            ortho.m[0]  =  2.0f / (right - left);
            ortho.m[5]  =  2.0f / (top - bottom);
            ortho.m[10] = -2.0f / (lightFar - lightNear);
            ortho.m[12] = -(right + left) / (right - left);
            ortho.m[13] = -(top + bottom) / (top - bottom);
            ortho.m[14] = -(lightFar + lightNear) / (lightFar - lightNear);
            ortho.m[15] = 1.0f;
            return ortho * lightView;
        } else {
            // 聚光�?
            vec3 dir = lightDir.normalized();
            vec3 target = lightPos + dir;
            // 选择合适的 up 向量，避免与 dir 平行
            vec3 up = vec3(0.0f, 1.0f, 0.0f);
            if (fabs(vec3::dot(dir, up)) > 0.99f) {
                up = vec3(1.0f, 0.0f, 0.0f);
            }
            mat4 lightView = lookAt(lightPos, target, up);
            mat4 lightProj = perspective(60.0f, 1.0f, lightNear, lightFar);
            return lightProj * lightView;
        }
    }

    // 计算点光�?个面的变换矩�?
    void getPointShadowMatrices(mat4* matrices) {
        float aspect = 1.0f;
        mat4 shadowProj = perspective(90.0f, aspect, lightNear, lightFar);
        matrices[0] = shadowProj * lookAt(lightPos, lightPos + vec3(1,0,0), vec3(0,-1,0));
        matrices[1] = shadowProj * lookAt(lightPos, lightPos + vec3(-1,0,0), vec3(0,-1,0));
        matrices[2] = shadowProj * lookAt(lightPos, lightPos + vec3(0,1,0), vec3(0,0,1));
        matrices[3] = shadowProj * lookAt(lightPos, lightPos + vec3(0,-1,0), vec3(0,0,-1));
        matrices[4] = shadowProj * lookAt(lightPos, lightPos + vec3(0,0,1), vec3(0,-1,0));
        matrices[5] = shadowProj * lookAt(lightPos, lightPos + vec3(0,0,-1), vec3(0,-1,0));
    }

    // 渲染场景几何体（用于深度pass和颜色pass�?
    void renderScene(Shader* shader) {
        // 平面
        mat4 planeModel;
        shader->setMat4("model", planeModel.data());
        glUniform3f(glGetUniformLocation(shader->Program, "objectColor"), 0.6f, 0.6f, 0.6f);
        glBindVertexArray(planeVAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        // 球体
        mat4 sphereModel;
        sphereModel = translate(sphereModel, vec3(0.0f, 0.5f, 0.0f));
        shader->setMat4("model", sphereModel.data());
        glUniform3f(glGetUniformLocation(shader->Program, "objectColor"), 0.8f, 0.2f, 0.2f);
        glBindVertexArray(sphereVAO);
        glDrawArrays(GL_TRIANGLES, 0, sphereVertexCount);

        // 第二个球�?
        mat4 sphere2Model;
        sphere2Model = translate(sphere2Model, vec3(1.5f, 0.5f, 1.0f));
        shader->setMat4("model", sphere2Model.data());
        glUniform3f(glGetUniformLocation(shader->Program, "objectColor"), 0.2f, 0.4f, 0.8f);
        glBindVertexArray(sphereVAO);
        glDrawArrays(GL_TRIANGLES, 0, sphereVertexCount);
    }

    void draw() override {
        glEnable(GL_DEPTH_TEST);
        glDisable(GL_SCISSOR_TEST);

        // ==== Pass 1: 渲染深度贴图 ====
        if (lightType == LIGHT_POINT) {
            glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
            glBindFramebuffer(GL_FRAMEBUFFER, pointDepthMapFBO);
            glClear(GL_DEPTH_BUFFER_BIT);

            pointDepthShader->use();
            glUniform3f(glGetUniformLocation(pointDepthShader->Program, "lightPos"),
                lightPos.x, lightPos.y, lightPos.z);
            glUniform1f(glGetUniformLocation(pointDepthShader->Program, "farPlane"), lightFar);

            mat4 shadowMatrices[6];
            getPointShadowMatrices(shadowMatrices);
            for (int i = 0; i < 6; i++) {
                char name[64];
                snprintf(name, sizeof(name), "shadowMatrices[%d]", i);
                glUniformMatrix4fv(glGetUniformLocation(pointDepthShader->Program, name), 1, GL_FALSE, shadowMatrices[i].data());
            }

            renderScene(pointDepthShader);
        } else {
            glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
            glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
            glClear(GL_DEPTH_BUFFER_BIT);

            depthShader->use();
            mat4 lightSpace = getLightSpaceMatrix();
            depthShader->setMat4("lightSpaceMatrix", lightSpace.data());

            renderScene(depthShader);
        }

        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        // ==== Pass 2: 渲染场景 ====
        glViewport(300, 0, 800, 700);
        glEnable(GL_SCISSOR_TEST);
        glScissor(300, 0, 800, 700);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        pbrShader->use();

        // MVP
        mat4 view = camera->getViewMatrix();
        mat4 proj = perspective(camera->Fov, 800.0f / 700.0f, 0.1f, 100.0f);
        pbrShader->setMat4("view", view.data());
        pbrShader->setMat4("projection", proj.data());

        // 光源参数
        glUniform3f(glGetUniformLocation(pbrShader->Program, "lightPos"), lightPos.x, lightPos.y, lightPos.z);
        vec3 dir = lightDir.normalized();
        glUniform3f(glGetUniformLocation(pbrShader->Program, "lightDir"), dir.x, dir.y, dir.z);
        glUniform3f(glGetUniformLocation(pbrShader->Program, "viewPos"), camera->Position.x, camera->Position.y, camera->Position.z);
        // 点光源需要更高强度来补偿衰减
        float lightIntensity = (lightType == LIGHT_POINT) ? 800.0f : 150.0f;
        glUniform3f(glGetUniformLocation(pbrShader->Program, "lightColor"), lightIntensity, lightIntensity, lightIntensity);
        glUniform1f(glGetUniformLocation(pbrShader->Program, "metallic"), 0.1f);
        glUniform1f(glGetUniformLocation(pbrShader->Program, "roughness"), 0.5f);
        glUniform1i(glGetUniformLocation(pbrShader->Program, "lightType"), lightType);
        glUniform1f(glGetUniformLocation(pbrShader->Program, "depthBias"), depthBias);
        glUniform1f(glGetUniformLocation(pbrShader->Program, "farPlane"), lightFar);
        glUniform1i(glGetUniformLocation(pbrShader->Program, "pcfRange"), pcfRange);

        // Light space 矩阵（方向光/聚光灯用，点光源传单位矩阵）
        if (lightType == LIGHT_POINT) {
            mat4 identity;
            pbrShader->setMat4("lightSpaceMatrix", identity.data());
        } else {
            mat4 lightSpace = getLightSpaceMatrix();
            pbrShader->setMat4("lightSpaceMatrix", lightSpace.data());
        }

        // 绑定阴影贴图
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, depthMap);
        glUniform1i(glGetUniformLocation(pbrShader->Program, "shadowMap"), 0);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_CUBE_MAP, pointDepthCubemap);
        glUniform1i(glGetUniformLocation(pbrShader->Program, "pointShadowMap"), 1);

        renderScene(pbrShader);
    }

    const char* name() const override { return "8. Shadow Mapping"; }
    const char* description() const override {
        return "Shadow Mapping with 3 light types.\n\n"
               "Light Types:\n"
               "  Directional - Orthographic projection\n"
               "  Spotlight   - Perspective + cutoff\n"
               "  Point Light - Cubemap (6 faces)\n\n"
               "Depth Bias:\n"
               "  Too small -> Shadow acne\n"
               "  Too large -> Peter Panning\n"
               "  Try adjusting the slider!\n\n"
               "Controls: Same as Effect 5/6/7\n"
               "  Hold LMB + Mouse - Look around\n"
               "  Hold LMB + WASD - Horizontal move\n"
               "  Release LMB + W/S - Up/Down\n"
               "  Scroll - Zoom";
    }

    ~Effect8_Shadow() override {
        if (initialized) {
            delete depthShader;
            delete pointDepthShader;
            delete pbrShader;
            delete camera;
            glDeleteVertexArrays(1, &sphereVAO);
            glDeleteBuffers(1, &sphereVBO);
            glDeleteVertexArrays(1, &planeVAO);
            glDeleteBuffers(1, &planeVBO);
            glDeleteFramebuffers(1, &depthMapFBO);
            glDeleteTextures(1, &depthMap);
            glDeleteFramebuffers(1, &pointDepthMapFBO);
            glDeleteTextures(1, &pointDepthCubemap);
        }
    }
};

// ============================================================
// 效果9：模�?+ PBR贴图 + 阴影
// Cyborg 模型站在地面上，方向�?+ 3x3 PCF 阴影
// ============================================================
struct Effect9_ModelShadow : public Effect {
    GLuint modelVAO, modelVBO;
    int modelVertexCount;

    GLuint planeVAO, planeVBO;

    GLuint depthMapFBO, depthMap;
    const unsigned int SHADOW_WIDTH = 1024;
    const unsigned int SHADOW_HEIGHT = 1024;

    Shader* depthShader;
    Shader* pbrShader;

    Camera* camera;

    vec3 lightPos;
    vec3 lightDir;
    float depthBias;

    // 纹理
    GLuint diffuseMap, normalMap, specularMap;

    void setup() override {
        if (initialized) return;
        // 加载模型
        ObjMesh mesh = loadOBJ("res/cyborg/cyborg.obj");
        modelVertexCount = mesh.vertexCount;

        glGenVertexArrays(1, &modelVAO);
        glGenBuffers(1, &modelVBO);
        glBindVertexArray(modelVAO);
        glBindBuffer(GL_ARRAY_BUFFER, modelVBO);
        glBufferData(GL_ARRAY_BUFFER, mesh.vertices.size() * sizeof(float), mesh.vertices.data(), GL_STATIC_DRAW);
        // pos(3) + normal(3) + uv(2) = 8
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
        glEnableVertexAttribArray(2);
        glBindVertexArray(0);

        // 地面
        float planeVerts[] = {
            -5.0f, 0.0f, -5.0f,  0.0f, 1.0f, 0.0f,  0.0f, 0.0f,
             5.0f, 0.0f, -5.0f,  0.0f, 1.0f, 0.0f,  5.0f, 0.0f,
             5.0f, 0.0f,  5.0f,  0.0f, 1.0f, 0.0f,  5.0f, 5.0f,
             5.0f, 0.0f,  5.0f,  0.0f, 1.0f, 0.0f,  5.0f, 5.0f,
            -5.0f, 0.0f,  5.0f,  0.0f, 1.0f, 0.0f,  0.0f, 5.0f,
            -5.0f, 0.0f, -5.0f,  0.0f, 1.0f, 0.0f,  0.0f, 0.0f,
        };
        glGenVertexArrays(1, &planeVAO);
        glGenBuffers(1, &planeVBO);
        glBindVertexArray(planeVAO);
        glBindBuffer(GL_ARRAY_BUFFER, planeVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(planeVerts), planeVerts, GL_STATIC_DRAW);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
        glEnableVertexAttribArray(2);
        glBindVertexArray(0);

        // 阴影贴图
        glGenFramebuffers(1, &depthMapFBO);
        glGenTextures(1, &depthMap);
        glBindTexture(GL_TEXTURE_2D, depthMap);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, SHADOW_WIDTH, SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
        float borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
        glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);
        glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthMap, 0);
        glDrawBuffer(GL_NONE);
        glReadBuffer(GL_NONE);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        // 着色器
        depthShader = Shader::fromFile("shaders/effect8/depth_vert.glsl", "shaders/effect8/depth_frag.glsl");
        pbrShader = Shader::fromFile("shaders/effect9/vert.glsl", "shaders/effect9/frag.glsl");

        // 加载贴图
        diffuseMap  = loadTexture("res/cyborg/cyborg_diffuse.png", true);
        normalMap   = loadTexture("res/cyborg/cyborg_normal.png");
        specularMap = loadTexture("res/cyborg/cyborg_specular.png");

        // 参数
        camera = new Camera(vec3(0.0f, 2.0f, 4.0f));
        lightPos = vec3(-2.0f, 4.0f, -1.0f);
        lightDir = vec3(0.3f, -1.0f, 0.2f);
        depthBias = 0.005f;

        initialized = true;
        std::cout << "[Effect9] Model + PBR + Shadow" << std::endl;
    }

    mat4 getLightSpaceMatrix() {
        mat4 lightView = lookAt(lightPos, vec3(0.0f, 0.0f, 0.0f), vec3(0.0f, 1.0f, 0.0f));
        float left = -5.0f, right = 5.0f, bottom = -5.0f, top = 5.0f;
        float nearP = 1.0f, farP = 25.0f;
        mat4 ortho;
        memset(ortho.m, 0, sizeof(ortho.m));
        ortho.m[0]  =  2.0f / (right - left);
        ortho.m[5]  =  2.0f / (top - bottom);
        ortho.m[10] = -2.0f / (farP - nearP);
        ortho.m[12] = -(right + left) / (right - left);
        ortho.m[13] = -(top + bottom) / (top - bottom);
        ortho.m[14] = -(farP + nearP) / (farP - nearP);
        ortho.m[15] = 1.0f;
        return ortho * lightView;
    }

    void renderScene(Shader* shader) {
        GLint useTexLoc = glGetUniformLocation(shader->Program, "useTextures");

        // 地面（无贴图，白色）
        glUniform1i(useTexLoc, 0);
        mat4 planeModel;
        shader->setMat4("model", planeModel.data());
        glBindVertexArray(planeVAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        // 模型（使用贴图）
        glUniform1i(useTexLoc, 1);
        mat4 modelMat;
        modelMat = translate(modelMat, vec3(0.0f, 0.0f, 0.0f));
        shader->setMat4("model", modelMat.data());
        glBindVertexArray(modelVAO);
        glDrawArrays(GL_TRIANGLES, 0, modelVertexCount);
    }

    void draw() override {
        glEnable(GL_DEPTH_TEST);
        glDisable(GL_SCISSOR_TEST);

        // Pass 1: 深度贴图
        glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
        glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
        glClear(GL_DEPTH_BUFFER_BIT);
        depthShader->use();
        mat4 lightSpace = getLightSpaceMatrix();
        depthShader->setMat4("lightSpaceMatrix", lightSpace.data());
        renderScene(depthShader);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        // Pass 2: 渲染场景
        glViewport(300, 0, 800, 700);
        glEnable(GL_SCISSOR_TEST);
        glScissor(300, 0, 800, 700);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        pbrShader->use();

        mat4 view = camera->getViewMatrix();
        mat4 proj = perspective(camera->Fov, 800.0f / 700.0f, 0.1f, 100.0f);
        pbrShader->setMat4("view", view.data());
        pbrShader->setMat4("projection", proj.data());
        pbrShader->setMat4("lightSpaceMatrix", lightSpace.data());

        vec3 dir = lightDir.normalized();
        glUniform3f(glGetUniformLocation(pbrShader->Program, "lightPos"), lightPos.x, lightPos.y, lightPos.z);
        glUniform3f(glGetUniformLocation(pbrShader->Program, "lightDir"), dir.x, dir.y, dir.z);
        glUniform3f(glGetUniformLocation(pbrShader->Program, "viewPos"), camera->Position.x, camera->Position.y, camera->Position.z);
        glUniform3f(glGetUniformLocation(pbrShader->Program, "lightColor"), 300.0f, 285.0f, 260.0f);  // 暖白�?
        glUniform1f(glGetUniformLocation(pbrShader->Program, "metallic"), 0.0f);  // �?specular 贴图控制
        glUniform1f(glGetUniformLocation(pbrShader->Program, "roughness"), 0.35f); // 稍微光滑，高光更集中
        glUniform1f(glGetUniformLocation(pbrShader->Program, "depthBias"), depthBias);

        // 绑定纹理
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, diffuseMap);
        glUniform1i(glGetUniformLocation(pbrShader->Program, "diffuseMap"), 0);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, normalMap);
        glUniform1i(glGetUniformLocation(pbrShader->Program, "normalMap"), 1);
        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, specularMap);
        glUniform1i(glGetUniformLocation(pbrShader->Program, "specularMap"), 2);
        glActiveTexture(GL_TEXTURE3);
        glBindTexture(GL_TEXTURE_2D, depthMap);
        glUniform1i(glGetUniformLocation(pbrShader->Program, "shadowMap"), 3);

        renderScene(pbrShader);
    }

    const char* name() const override { return "9. Model + PBR + Shadow"; }
    const char* description() const override {
        return "Cyborg model with PBR textures\nand 3x3 PCF shadow mapping.\n\n"
               "Textures:\n"
               "  diffuse.png  - Base color\n"
               "  normal.png   - Surface normals\n"
               "  specular.png - Specular/roughness\n\n"
               "Light: Directional light\n"
               "Shadow: 3x3 PCF soft shadow\n\n"
               "Controls: Same as Effect 5-8\n"
               "  Hold LMB + Mouse - Look around\n"
               "  Hold LMB + WASD - Horizontal move\n"
               "  Release LMB + W/S - Up/Down\n"
               "  Scroll - Zoom";
    }

    ~Effect9_ModelShadow() override {
        if (initialized) {
            delete depthShader;
            delete pbrShader;
            delete camera;
            glDeleteVertexArrays(1, &modelVAO);
            glDeleteBuffers(1, &modelVBO);
            glDeleteVertexArrays(1, &planeVAO);
            glDeleteBuffers(1, &planeVBO);
            glDeleteFramebuffers(1, &depthMapFBO);
            glDeleteTextures(1, &depthMap);
            glDeleteTextures(1, &diffuseMap);
            glDeleteTextures(1, &normalMap);
            glDeleteTextures(1, &specularMap);
        }
    }
};

// =============================================================
//  Effect 10: glTF PBR Model (Mimic - standard Metallic-Roughness)
// =============================================================
struct Effect10_GltfModel : public Effect {
    Shader*    shader    = nullptr;
    Camera*    camera    = nullptr;
    GltfModel  gltfModel;

    // 光照参数（可�?UI 调整�?
    float lightDirX = -0.5f, lightDirY = -1.0f, lightDirZ = -0.3f;
    float lightIntensity = 8.0f;

    const char* name() const override { return "9. glTF PBR Model"; }
    const char* description() const override {
        return "glTF 2.0 PBR Model (FNAF Mimic)\n\n"
               "Standard Metallic-Roughness workflow:\n"
               "- baseColor: albedo (sRGB)\n"
               "- metallicRoughness: G=roughness, B=metallic\n"
               "- normal map (tangent-space)\n"
               "- emissive (eyes glow)\n\n"
               "Controls:\n"
               "  Hold LMB + drag - Rotate camera\n"
               "  WASD - Move camera\n"
               "  Scroll - Zoom";
    }

    void setup() override {
        if (initialized) return;

        shader = Shader::fromFile("shaders/effect10/vert.glsl", "shaders/effect10/frag.glsl");

        // 探测模型路径
        std::vector<std::string> paths = {
            "res/hk_p30l_reupload/scene.gltf",
            "../../res/hk_p30l_reupload/scene.gltf",
            "../res/hk_p30l_reupload/scene.gltf",
        };
        std::string modelPath;
        for (auto& p : paths) {
            FILE* f = fopen(p.c_str(), "r");
            if (f) { fclose(f); modelPath = p; break; }
        }
        if (modelPath.empty()) {
            std::cerr << "[Effect10] Cannot find scene.gltf\n";
            return;
        }

        gltfModel = loadGltf(modelPath);

        camera = new Camera(vec3(-2.5f, 0.4f, 0.0f));
        camera->Yaw   = 5.8f;
        camera->Pitch = -6.3f;
        camera->updateCameraVectors();

        glEnable(GL_DEPTH_TEST);
        initialized = true;
    }

    void draw() override {
        if (!initialized) setup();
        if (gltfModel.meshes.empty()) return;

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glEnable(GL_DEPTH_TEST);

        mat4 view       = camera->getViewMatrix();
        mat4 projection = perspective(camera->Fov, 800.0f / 700.0f, 0.1f, 100.0f);

        // 手枪模型：放�?倍（列主�? m[0]=col0row0, m[5]=col1row1, m[10]=col2row2�?
        mat4 modelMat;
        modelMat.m[0]  = 5.0f;
        modelMat.m[5]  = 5.0f;
        modelMat.m[10] = 5.0f;

        shader->use();
        glUniformMatrix4fv(glGetUniformLocation(shader->Program, "model"), 1, GL_FALSE, modelMat.data());
        glUniformMatrix4fv(glGetUniformLocation(shader->Program, "view"), 1, GL_FALSE, view.data());
        glUniformMatrix4fv(glGetUniformLocation(shader->Program, "projection"), 1, GL_FALSE, projection.data());

        vec3 ld = vec3(lightDirX, lightDirY, lightDirZ).normalized();
        glUniform3f(glGetUniformLocation(shader->Program, "lightDir"), ld.x, ld.y, ld.z);
        float lc = lightIntensity;
        glUniform3f(glGetUniformLocation(shader->Program, "lightColor"), lc, lc * 0.95f, lc * 0.88f);

        // 补光：从右下方来，强度是主光�?30%，偏冷色
        vec3 fd = vec3(-ld.x * 0.6f, -0.3f, -ld.z * 0.6f).normalized();
        float fc = lc * 0.3f;
        glUniform3f(glGetUniformLocation(shader->Program, "fillLightDir"), fd.x, fd.y, fd.z);
        glUniform3f(glGetUniformLocation(shader->Program, "fillLightColor"), fc * 0.8f, fc * 0.85f, fc);

        glUniform3f(glGetUniformLocation(shader->Program, "viewPos"),
                    camera->Position.x, camera->Position.y, camera->Position.z);

        // 绑定贴图 uniform 槽位
        glUniform1i(glGetUniformLocation(shader->Program, "baseColorMap"),     0);
        glUniform1i(glGetUniformLocation(shader->Program, "metallicRoughMap"), 1);
        glUniform1i(glGetUniformLocation(shader->Program, "normalMap"),        2);
        glUniform1i(glGetUniformLocation(shader->Program, "emissiveMap"),      3);

        for (const auto& mesh : gltfModel.meshes) {
            int mi = mesh.materialIndex;
            GltfMaterial mat{};
            if (mi >= 0 && mi < (int)gltfModel.materials.size())
                mat = gltfModel.materials[mi];

            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, mat.baseColorTex);

            glActiveTexture(GL_TEXTURE1);
            glBindTexture(GL_TEXTURE_2D, mat.metallicRoughTex);

            glActiveTexture(GL_TEXTURE2);
            glBindTexture(GL_TEXTURE_2D, mat.normalTex);
            glUniform1i(glGetUniformLocation(shader->Program, "hasNormalMap"), mat.normalTex > 0 ? 1 : 0);

            glActiveTexture(GL_TEXTURE3);
            glBindTexture(GL_TEXTURE_2D, mat.emissiveTex);
            glUniform1i(glGetUniformLocation(shader->Program, "hasEmissiveMap"), mat.emissiveTex > 0 ? 1 : 0);

            glBindVertexArray(mesh.VAO);
            glDrawElements(GL_TRIANGLES, mesh.indexCount, GL_UNSIGNED_INT, 0);
        }
        glBindVertexArray(0);
    }


    ~Effect10_GltfModel() override {
        if (initialized) {
            delete shader;
            delete camera;
            for (auto& m : gltfModel.meshes) {
                glDeleteVertexArrays(1, &m.VAO);
                glDeleteBuffers(1, &m.VBO);
                glDeleteBuffers(1, &m.EBO);
            }
            for (auto& mat : gltfModel.materials) {
                if (mat.baseColorTex)     glDeleteTextures(1, &mat.baseColorTex);
                if (mat.metallicRoughTex) glDeleteTextures(1, &mat.metallicRoughTex);
                if (mat.normalTex)        glDeleteTextures(1, &mat.normalTex);
                if (mat.emissiveTex)      glDeleteTextures(1, &mat.emissiveTex);
            }
        }
    }
};

// =============================================================
//  Effect 11: HDR Bloom (Mimic glTF + 3-pass HDR pipeline)
// =============================================================
struct Effect11_HdrBloom : public Effect {
    Shader* geoShader       = nullptr;
    Shader* brightpassShader = nullptr;
    Shader* blurShader      = nullptr;
    Shader* compShader      = nullptr;
    Camera* camera       = nullptr;
    GltfModel gltfModel;

    // HDR FBO (�?attachment: 只有场景颜色)
    GLuint hdrFBO = 0;
    GLuint hdrColorTex = 0, depthRBO = 0;

    // Bright Pass FBO
    GLuint brightFBO = 0;
    GLuint brightTex = 0;

    // Ping-Pong FBO
    GLuint pingpongFBO[2] = {0, 0};
    GLuint pingpongTex[2] = {0, 0};
    int blurW = 0, blurH = 0;

    // Full-screen quad
    GLuint quadVAO = 0, quadVBO = 0;

    // Viewport size (fixed for FBO creation)
    int fbW = 800, fbH = 700;

    // UI params
    bool  bloomEnabled    = true;
    float lightIntensity  = 8.0f;
    float bloomThreshold  = 1.0f;
    float bloomStrength   = 0.8f;
    float exposure        = 1.0f;
    float lightDirX = -0.5f, lightDirY = -1.0f, lightDirZ = -0.3f;

    const char* name() const override { return "10. HDR + Bloom"; }
    const char* description() const override {
        return "HDR Bloom - 3-pass pipeline:\n"
               "1. Geometry: PBR to RGBA16F MRT\n"
               "2. Blur: Ping-Pong Gaussian blur\n"
               "3. Composite: Bloom + Exposure Tone Map\n\n"
               "Adjust Light Intensity to see bloom grow!\n"
               "  Hold LMB + drag - Rotate\n  WASD - Move";
    }

    void setup() override {
        if (initialized) return;

        // --- 加载 Shader ---
        geoShader        = Shader::fromFile("shaders/effect11/geometry.vert",  "shaders/effect11/geometry.frag");
        brightpassShader = Shader::fromFile("shaders/effect11/blur.vert",      "shaders/effect11/brightpass.frag");
        blurShader       = Shader::fromFile("shaders/effect11/blur.vert",      "shaders/effect11/blur.frag");
        compShader       = Shader::fromFile("shaders/effect11/composite.vert", "shaders/effect11/composite.frag");

        // --- 加载模型 ---
        std::vector<std::string> paths = {
            "res/hk_p30l_reupload/scene.gltf",
            "../../res/hk_p30l_reupload/scene.gltf",
        };
        for (auto& p : paths) {
            FILE* f = fopen(p.c_str(), "r");
            if (f) { fclose(f); gltfModel = loadGltf(p); break; }
        }

        // --- 摄像�?---
        camera = new Camera(vec3(-2.5f, 0.4f, 0.0f));
        camera->Yaw = 5.8f; camera->Pitch = -6.3f;
        camera->updateCameraVectors();

        // --- HDR FBO (MRT) ---
        glGenFramebuffers(1, &hdrFBO);
        glBindFramebuffer(GL_FRAMEBUFFER, hdrFBO);

        // �?attachment: 场景颜色
        glGenTextures(1, &hdrColorTex);
        glBindTexture(GL_TEXTURE_2D, hdrColorTex);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, fbW, fbH, 0, GL_RGBA, GL_FLOAT, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, hdrColorTex, 0);

        // Depth RBO
        glGenRenderbuffers(1, &depthRBO);
        glBindRenderbuffer(GL_RENDERBUFFER, depthRBO);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, fbW, fbH);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, depthRBO);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        // --- Bright Pass FBO（单独一�?FBO，全屏后处理输出�?--
        glGenFramebuffers(1, &brightFBO);
        glBindFramebuffer(GL_FRAMEBUFFER, brightFBO);
        glGenTextures(1, &brightTex);
        glBindTexture(GL_TEXTURE_2D, brightTex);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, fbW, fbH, 0, GL_RGBA, GL_FLOAT, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, brightTex, 0);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        // --- Ping-Pong FBO ---
        // Ping-pong blur FBO 使用半分辨率，让模糊覆盖更大范围
        blurW = fbW / 2;
        blurH = fbH / 2;
        glGenFramebuffers(2, pingpongFBO);
        glGenTextures(2, pingpongTex);
        for (int i = 0; i < 2; i++) {
            glBindFramebuffer(GL_FRAMEBUFFER, pingpongFBO[i]);
            glBindTexture(GL_TEXTURE_2D, pingpongTex[i]);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, blurW, blurH, 0, GL_RGBA, GL_FLOAT, nullptr);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, pingpongTex[i], 0);
        }
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        // --- Full-screen Quad ---
        float quadVerts[] = {
            // pos      // uv
            -1.0f,  1.0f, 0.0f, 1.0f,
            -1.0f, -1.0f, 0.0f, 0.0f,
             1.0f, -1.0f, 1.0f, 0.0f,
            -1.0f,  1.0f, 0.0f, 1.0f,
             1.0f, -1.0f, 1.0f, 0.0f,
             1.0f,  1.0f, 1.0f, 1.0f,
        };
        glGenVertexArrays(1, &quadVAO);
        glGenBuffers(1, &quadVBO);
        glBindVertexArray(quadVAO);
        glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(quadVerts), quadVerts, GL_STATIC_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4*sizeof(float), (void*)0);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4*sizeof(float), (void*)(2*sizeof(float)));
        glBindVertexArray(0);

        glEnable(GL_DEPTH_TEST);
        initialized = true;
    }

    // 辅助：设置模�?贴图 uniforms（供 geometry pass 使用�?
    void bindMaterialAndDraw(Shader* sh) {
        glUniform1i(glGetUniformLocation(sh->Program, "baseColorMap"),     0);
        glUniform1i(glGetUniformLocation(sh->Program, "metallicRoughMap"), 1);
        glUniform1i(glGetUniformLocation(sh->Program, "normalMap"),        2);
        glUniform1i(glGetUniformLocation(sh->Program, "emissiveMap"),      3);

        for (const auto& mesh : gltfModel.meshes) {
            int mi = mesh.materialIndex;
            GltfMaterial mat{};
            if (mi >= 0 && mi < (int)gltfModel.materials.size())
                mat = gltfModel.materials[mi];

            glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D, mat.baseColorTex);
            glActiveTexture(GL_TEXTURE1); glBindTexture(GL_TEXTURE_2D, mat.metallicRoughTex);
            glActiveTexture(GL_TEXTURE2); glBindTexture(GL_TEXTURE_2D, mat.normalTex);
            glUniform1i(glGetUniformLocation(sh->Program, "hasNormalMap"), mat.normalTex > 0 ? 1 : 0);
            glActiveTexture(GL_TEXTURE3); glBindTexture(GL_TEXTURE_2D, mat.emissiveTex);
            glUniform1i(glGetUniformLocation(sh->Program, "hasEmissiveMap"), mat.emissiveTex > 0 ? 1 : 0);

            glBindVertexArray(mesh.VAO);
            glDrawElements(GL_TRIANGLES, mesh.indexCount, GL_UNSIGNED_INT, 0);
        }
        glBindVertexArray(0);
    }

    void draw() override {
        if (!initialized) setup();
        if (gltfModel.meshes.empty()) return;

        mat4 view       = camera->getViewMatrix();
        mat4 projection = perspective(camera->Fov, (float)fbW / fbH, 0.1f, 100.0f);
        // 手枪模型：放�?�?
        mat4 modelMat;
        modelMat.m[0]  = 5.0f;
        modelMat.m[5]  = 5.0f;
        modelMat.m[10] = 5.0f;

        vec3 ld = vec3(lightDirX, lightDirY, lightDirZ).normalized();
        float lc = lightIntensity;
        vec3 fd = vec3(-ld.x*0.6f, -0.3f, -ld.z*0.6f).normalized();
        float fc = lc * 0.3f;

        // =========================================
        // Pass 1: Geometry �?HDR FBO
        // =========================================
        glDisable(GL_SCISSOR_TEST);  // 离屏 FBO 不受 scissor 影响，关�?
        glBindFramebuffer(GL_FRAMEBUFFER, hdrFBO);
        glViewport(0, 0, fbW, fbH);
        glClearColor(0.05f, 0.05f, 0.08f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glEnable(GL_DEPTH_TEST);

        geoShader->use();
        glUniformMatrix4fv(glGetUniformLocation(geoShader->Program, "model"),      1, GL_FALSE, modelMat.data());
        glUniformMatrix4fv(glGetUniformLocation(geoShader->Program, "view"),       1, GL_FALSE, view.data());
        glUniformMatrix4fv(glGetUniformLocation(geoShader->Program, "projection"), 1, GL_FALSE, projection.data());
        glUniform3f(glGetUniformLocation(geoShader->Program, "lightDir"),       ld.x, ld.y, ld.z);
        glUniform3f(glGetUniformLocation(geoShader->Program, "lightColor"),     lc, lc*0.95f, lc*0.88f);
        glUniform3f(glGetUniformLocation(geoShader->Program, "fillLightDir"),   fd.x, fd.y, fd.z);
        glUniform3f(glGetUniformLocation(geoShader->Program, "fillLightColor"), fc*0.8f, fc*0.85f, fc);
        glUniform3f(glGetUniformLocation(geoShader->Program, "viewPos"),
                    camera->Position.x, camera->Position.y, camera->Position.z);
        glUniform1f(glGetUniformLocation(geoShader->Program, "bloomThreshold"), bloomThreshold);
        bindMaterialAndDraw(geoShader);

        // =========================================
        // Pass 2 & 3: Bright Pass + Blur（仅 bloomEnabled 时执行）
        // =========================================
        if (bloomEnabled) {
        glBindFramebuffer(GL_FRAMEBUFFER, brightFBO);
        glViewport(0, 0, fbW, fbH);
        glDisable(GL_DEPTH_TEST);
        brightpassShader->use();
        glUniform1i(glGetUniformLocation(brightpassShader->Program, "hdrBuffer"), 0);
        glUniform1f(glGetUniformLocation(brightpassShader->Program, "bloomThreshold"), bloomThreshold);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, hdrColorTex);
        glBindVertexArray(quadVAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        } // end if bloomEnabled

        // =========================================
        // Pass 3: Ping-Pong Blur（仅 bloomEnabled 时执行）
        // =========================================
        if (bloomEnabled) {
        bool horizontal = true, firstIter = true;
        blurShader->use();
        glUniform1i(glGetUniformLocation(blurShader->Program, "image"), 0);
        for (int i = 0; i < 20; i++) {
            glBindFramebuffer(GL_FRAMEBUFFER, pingpongFBO[horizontal ? 1 : 0]);
            glViewport(0, 0, blurW, blurH);
            glUniform1i(glGetUniformLocation(blurShader->Program, "horizontal"), horizontal ? 1 : 0);
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, firstIter ? brightTex : pingpongTex[horizontal ? 0 : 1]);
            glDisable(GL_DEPTH_TEST);
            glBindVertexArray(quadVAO);
            glDrawArrays(GL_TRIANGLES, 0, 6);
            horizontal = !horizontal;
            firstIter  = false;
        }
        } // end if bloomEnabled
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        // =========================================
        // Pass 3: Composite �?默认帧缓�?
        // 沿用 main.cpp �?draw() 前设置的 viewport (300, 0, 800, 700)
        // =========================================
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        // 不调�?glViewport，让 main.cpp �?scissor+viewport 生效
        glDisable(GL_DEPTH_TEST);
        glDisable(GL_SCISSOR_TEST);  // 先关 scissor，避免被裁剪
        glViewport(300, 0, 800, 700);
        compShader->use();
        glUniform1i(glGetUniformLocation(compShader->Program, "hdrBuffer"),    0);
        glUniform1i(glGetUniformLocation(compShader->Program, "bloomBlur"),    1);
        glUniform1f(glGetUniformLocation(compShader->Program, "exposure"),      exposure);
        glUniform1f(glGetUniformLocation(compShader->Program, "bloomStrength"), bloomEnabled ? bloomStrength : 0.0f);
        glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D, hdrColorTex);
        glActiveTexture(GL_TEXTURE1); glBindTexture(GL_TEXTURE_2D, pingpongTex[0]);
        glBindVertexArray(quadVAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);
        glEnable(GL_DEPTH_TEST);
    }

    ~Effect11_HdrBloom() override {
        if (initialized) {
            delete geoShader; delete brightpassShader; delete blurShader; delete compShader; delete camera;
            glDeleteFramebuffers(1, &hdrFBO);
            glDeleteTextures(1, &hdrColorTex);
            glDeleteRenderbuffers(1, &depthRBO);
            glDeleteFramebuffers(1, &brightFBO);
            glDeleteTextures(1, &brightTex);
            glDeleteFramebuffers(2, pingpongFBO);
            glDeleteTextures(2, pingpongTex);
            glDeleteVertexArrays(1, &quadVAO);
            glDeleteBuffers(1, &quadVBO);
            for (auto& m : gltfModel.meshes) {
                glDeleteVertexArrays(1, &m.VAO);
                glDeleteBuffers(1, &m.VBO);
                glDeleteBuffers(1, &m.EBO);
            }
            for (auto& mat : gltfModel.materials) {
                if (mat.baseColorTex)     glDeleteTextures(1, &mat.baseColorTex);
                if (mat.metallicRoughTex) glDeleteTextures(1, &mat.metallicRoughTex);
                if (mat.normalTex)        glDeleteTextures(1, &mat.normalTex);
                if (mat.emissiveTex)      glDeleteTextures(1, &mat.emissiveTex);
            }
        }
    }
};

#endif
