#ifndef SHADER_H
#define SHADER_H

#include <GL/glew.h>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>

class Shader {
public:
    GLuint Program;

    // 从源码字符串创建（保留兼容）
    Shader(const char* vertexSource, const char* fragmentSource) {
        GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertexSource);
        GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentSource);

        Program = glCreateProgram();
        glAttachShader(Program, vertexShader);
        glAttachShader(Program, fragmentShader);
        glLinkProgram(Program);

        checkLinkErrors();

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
    }

    // 从文件路径创建着色器
    // vertPath: 顶点着色器文件路径
    // fragPath: 片段着色器文件路径
    // geomPath: 几何着色器文件路径（可选，传 nullptr 跳过）
    static Shader* fromFile(const std::string& vertPath, const std::string& fragPath, const std::string& geomPath = "") {
        std::string vertCode = readFile(vertPath);
        std::string fragCode = readFile(fragPath);

        if (vertCode.empty() || fragCode.empty()) {
            std::cerr << "ERROR::SHADER::FILE_NOT_FOUND: " << vertPath << " or " << fragPath << std::endl;
            // 返回一个用空着色器创建的对象（会报错但不会崩溃）
            return new Shader("#version 330 core\nvoid main(){}", "#version 330 core\nvoid main(){}");
        }

        GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertCode.c_str());
        GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragCode.c_str());
        GLuint geometryShader = 0;

        if (!geomPath.empty()) {
            std::string geomCode = readFile(geomPath);
            if (!geomCode.empty()) {
                geometryShader = compileShader(GL_GEOMETRY_SHADER, geomCode.c_str());
            }
        }

        Shader* shader = new Shader("#version 330 core\nvoid main(){}", "#version 330 core\nvoid main(){}");
        glDeleteProgram(shader->Program);

        shader->Program = glCreateProgram();
        glAttachShader(shader->Program, vertexShader);
        glAttachShader(shader->Program, fragmentShader);
        if (geometryShader) glAttachShader(shader->Program, geometryShader);
        glLinkProgram(shader->Program);

        shader->checkLinkErrors();

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        if (geometryShader) glDeleteShader(geometryShader);

        return shader;
    }

    void use() const {
        glUseProgram(Program);
    }

    void setFloat(const std::string& name, float value) const {
        glUniform1f(glGetUniformLocation(Program, name.c_str()), value);
    }

    void setInt(const std::string& name, int value) const {
        glUniform1i(glGetUniformLocation(Program, name.c_str()), value);
    }

    void setMat4(const std::string& name, const float* value) const {
        glUniformMatrix4fv(glGetUniformLocation(Program, name.c_str()), 1, GL_FALSE, value);
    }

private:
    void checkLinkErrors() {
        GLint success;
        glGetProgramiv(Program, GL_LINK_STATUS, &success);
        if (!success) {
            char infoLog[1024];
            glGetProgramInfoLog(Program, 1024, nullptr, infoLog);
            std::cerr << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
        }
    }

    static GLuint compileShader(GLenum type, const char* source) {
        GLuint shader = glCreateShader(type);
        glShaderSource(shader, 1, &source, nullptr);
        glCompileShader(shader);

        GLint success;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            char infoLog[1024];
            glGetShaderInfoLog(shader, 1024, nullptr, infoLog);
            std::cerr << "ERROR::SHADER::COMPILATION_FAILED\n" << infoLog << std::endl;
        }

        return shader;
    }

    static std::string readFile(const std::string& path) {
        // 尝试多个路径
        std::vector<std::string> paths = { path, "../../" + path, "../" + path };
        for (const auto& p : paths) {
            std::ifstream file(p);
            if (file.is_open()) {
                std::stringstream ss;
                ss << file.rdbuf();
                std::cout << "[Shader] Loaded: " << p << " (" << ss.str().size() << " bytes)" << std::endl;
                return ss.str();
            }
        }
        std::cerr << "[Shader] FAILED to load: " << path << std::endl;
        return "";
    }
};

#endif