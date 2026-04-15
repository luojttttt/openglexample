#ifndef MATH_UTILS_H
#define MATH_UTILS_H

#include <cmath>
#include <cstring>

const float PI = 3.14159265358979323846f;

inline float radians(float degrees) {
    return degrees * PI / 180.0f;
}

// ============================================================
// vec3 - 三维向量
// ============================================================
struct vec3 {
    float x, y, z;

    vec3() : x(0), y(0), z(0) {}
    vec3(float x, float y, float z) : x(x), y(y), z(z) {}

    vec3 operator+(const vec3& v) const { return vec3(x + v.x, y + v.y, z + v.z); }
    vec3 operator-(const vec3& v) const { return vec3(x - v.x, y - v.y, z - v.z); }
    vec3 operator*(float s) const { return vec3(x * s, y * s, z * s); }
    vec3 operator/(float s) const { return vec3(x / s, y / s, z / s); }
    vec3 operator-() const { return vec3(-x, -y, -z); }

    vec3& operator+=(const vec3& v) { x += v.x; y += v.y; z += v.z; return *this; }
    vec3& operator-=(const vec3& v) { x -= v.x; y -= v.y; z -= v.z; return *this; }

    float length() const { return std::sqrt(x * x + y * y + z * z); }

    vec3 normalized() const {
        float len = length();
        if (len > 0.0001f) return *this / len;
        return vec3(0, 0, 0);
    }

    static vec3 cross(const vec3& a, const vec3& b) {
        return vec3(
            a.y * b.z - a.z * b.y,
            a.z * b.x - a.x * b.z,
            a.x * b.y - a.y * b.x
        );
    }

    static float dot(const vec3& a, const vec3& b) {
        return a.x * b.x + a.y * b.y + a.z * b.z;
    }
};

inline vec3 operator*(float s, const vec3& v) { return v * s; }

// ============================================================
// mat4 - 4x4 矩阵（列主序，与 OpenGL 一致）
// ============================================================
struct mat4 {
    float m[16]; // 列主序: m[col*4 + row]

    mat4() { identity(); }

    void identity() {
        std::memset(m, 0, sizeof(m));
        m[0] = m[5] = m[10] = m[15] = 1.0f;
    }

    float& operator()(int row, int col) { return m[col * 4 + row]; }
    float operator()(int row, int col) const { return m[col * 4 + row]; }

    // 矩阵乘法
    mat4 operator*(const mat4& other) const {
        mat4 result;
        std::memset(result.m, 0, sizeof(result.m));
        for (int col = 0; col < 4; col++) {
            for (int row = 0; row < 4; row++) {
                for (int k = 0; k < 4; k++) {
                    result.m[col * 4 + row] += m[k * 4 + row] * other.m[col * 4 + k];
                }
            }
        }
        return result;
    }

    // 获取列主序数据指针（直接传给 OpenGL）
    const float* data() const { return m; }
};

// 透视投影矩阵
inline mat4 perspective(float fovDeg, float aspect, float nearP, float farP) {
    mat4 result;
    std::memset(result.m, 0, sizeof(result.m));

    float tanHalfFov = std::tan(radians(fovDeg) / 2.0f);

    result.m[0] = 1.0f / (aspect * tanHalfFov);
    result.m[5] = 1.0f / tanHalfFov;
    result.m[10] = -(farP + nearP) / (farP - nearP);
    result.m[11] = -1.0f;
    result.m[14] = -(2.0f * farP * nearP) / (farP - nearP);
    result.m[15] = 0.0f;

    return result;
}

// lookAt 矩阵
inline mat4 lookAt(const vec3& eye, const vec3& center, const vec3& up) {
    vec3 f = (center - eye).normalized();  // forward
    vec3 s = vec3::cross(f, up).normalized();  // right
    vec3 u = vec3::cross(s, f);  // up

    mat4 result;
    std::memset(result.m, 0, sizeof(result.m));

    result.m[0]  = s.x;
    result.m[4]  = s.y;
    result.m[8]  = s.z;
    result.m[1]  = u.x;
    result.m[5]  = u.y;
    result.m[9]  = u.z;
    result.m[2]  = -f.x;
    result.m[6]  = -f.y;
    result.m[10] = -f.z;
    result.m[12] = -vec3::dot(s, eye);
    result.m[13] = -vec3::dot(u, eye);
    result.m[14] =  vec3::dot(f, eye);
    result.m[15] = 1.0f;

    return result;
}

// 平移矩阵
inline mat4 translate(const mat4& m, const vec3& v) {
    mat4 result = m;
    result.m[12] += m.m[0] * v.x + m.m[4] * v.y + m.m[8] * v.z;
    result.m[13] += m.m[1] * v.x + m.m[5] * v.y + m.m[9] * v.z;
    result.m[14] += m.m[2] * v.x + m.m[6] * v.y + m.m[10] * v.z;
    result.m[15] += m.m[3] * v.x + m.m[7] * v.y + m.m[11] * v.z;
    return result;
}

// 绕 Y 轴旋转矩阵
inline mat4 rotateY(const mat4& m, float angleDeg) {
    float rad = radians(angleDeg);
    float c = std::cos(rad);
    float s = std::sin(rad);

    mat4 rot;
    std::memset(rot.m, 0, sizeof(rot.m));
    rot.m[0] = c;
    rot.m[2] = -s;
    rot.m[5] = 1.0f;
    rot.m[8] = s;
    rot.m[10] = c;
    rot.m[15] = 1.0f;

    return m * rot;
}

// 绕 X 轴旋转矩阵
inline mat4 rotateX(const mat4& m, float angleDeg) {
    float rad = radians(angleDeg);
    float c = std::cos(rad);
    float s = std::sin(rad);

    mat4 rot;
    std::memset(rot.m, 0, sizeof(rot.m));
    rot.m[0] = 1.0f;
    rot.m[5] = c;
    rot.m[6] = s;
    rot.m[9] = -s;
    rot.m[10] = c;
    rot.m[15] = 1.0f;

    return m * rot;
}

#endif
