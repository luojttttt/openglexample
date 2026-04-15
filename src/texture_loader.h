#ifndef TEXTURE_LOADER_H
#define TEXTURE_LOADER_H

#include <GL/glew.h>
#include <iostream>
#include <string>

// stb_image 实现（只在一个编译单元中）
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

// 加载纹理并创建 OpenGL 纹理对象
// path: 图片文件路径
// gamma: 是否进行 gamma 校正（sRGB）
// 返回: 纹理 ID，加载失败返回 0
inline GLuint loadTexture(const char* path, bool gamma = false) {
    GLuint textureID;
    glGenTextures(1, &textureID);

    int width, height, nrComponents;
    stbi_set_flip_vertically_on_load(true);

    // 尝试多个路径：相对路径 + 从 build/Release 向上查找
    unsigned char* data = nullptr;
    std::string paths[] = { std::string(path), std::string("../../") + path, std::string("../") + path };
    for (const auto& p : paths) {
        data = stbi_load(p.c_str(), &width, &height, &nrComponents, 0);
        if (data) break;
    }

    if (data) {
        GLenum internalFormat;
        GLenum dataFormat;
        if (nrComponents == 1) {
            internalFormat = dataFormat = GL_RED;
        } else if (nrComponents == 3) {
            internalFormat = gamma ? GL_SRGB : GL_RGB;
            dataFormat = GL_RGB;
        } else if (nrComponents == 4) {
            internalFormat = gamma ? GL_SRGB_ALPHA : GL_RGBA;
            dataFormat = GL_RGBA;
        } else {
            internalFormat = dataFormat = GL_RGB;
        }

        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, dataFormat, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        // 纹理参数
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        stbi_image_free(data);
    } else {
        std::cerr << "ERROR: Texture failed to load at path: " << path << std::endl;
        stbi_image_free(data);
        glDeleteTextures(1, &textureID);
        return 0;
    }

    return textureID;
}

#endif
