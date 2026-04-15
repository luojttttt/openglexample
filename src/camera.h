#ifndef CAMERA_H
#define CAMERA_H

#include "math_utils.h"

// 摄像机移动方向枚举
enum CameraMovement {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT
};

class Camera {
public:
    // 摄像机属性
    vec3 Position;
    vec3 Front;
    vec3 Up;
    vec3 Right;
    vec3 WorldUp;

    // 欧拉角
    float Yaw;
    float Pitch;

    // 摄像机参数
    float MovementSpeed;
    float MouseSensitivity;
    float Fov;

    Camera(vec3 position = vec3(0.0f, 0.0f, 3.0f),
           vec3 up = vec3(0.0f, 1.0f, 0.0f),
           float yaw = -90.0f,
           float pitch = 0.0f)
        : Front(vec3(0.0f, 0.0f, -1.0f)),
          MovementSpeed(2.5f),
          MouseSensitivity(0.1f),
          Fov(45.0f)
    {
        Position = position;
        WorldUp = up;
        Yaw = yaw;
        Pitch = pitch;
        updateCameraVectors();
    }

    // 获取 View 矩阵
    mat4 getViewMatrix() const {
        return lookAt(Position, Position + Front, Up);
    }

    // 处理键盘输入
    void processKeyboard(CameraMovement direction, float deltaTime) {
        float velocity = MovementSpeed * deltaTime;
        if (direction == FORWARD)  Position += Front * velocity;
        if (direction == BACKWARD) Position -= Front * velocity;
        if (direction == LEFT)     Position -= Right * velocity;
        if (direction == RIGHT)    Position += Right * velocity;
    }

    // 处理鼠标移动
    void processMouseMovement(float xoffset, float yoffset, bool constrainPitch = true) {
        xoffset *= MouseSensitivity;
        yoffset *= MouseSensitivity;

        Yaw   += xoffset;
        Pitch += yoffset;

        // 限制俯仰角
        if (constrainPitch) {
            if (Pitch > 89.0f)  Pitch = 89.0f;
            if (Pitch < -89.0f) Pitch = -89.0f;
        }

        updateCameraVectors();
    }

    // 处理鼠标滚轮
    void processMouseScroll(float yoffset) {
        Fov -= yoffset;
        if (Fov < 1.0f)   Fov = 1.0f;
        if (Fov > 45.0f)  Fov = 45.0f;
    }

public:
    // 根据欧拉角更新前、右、上向量
    void updateCameraVectors() {
        vec3 front;
        front.x = std::cos(radians(Yaw)) * std::cos(radians(Pitch));
        front.y = std::sin(radians(Pitch));
        front.z = std::sin(radians(Yaw)) * std::cos(radians(Pitch));
        Front = front.normalized();

        Right = vec3::cross(Front, WorldUp).normalized();
        Up    = vec3::cross(Right, Front).normalized();
    }
};

#endif
