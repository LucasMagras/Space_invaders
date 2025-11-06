#pragma once
#include <string>
#include <glm/glm.hpp>
#include <GL/glew.h>

class Shader {
public:
    GLuint ID;
    Shader() = default;
    Shader(const char* vertexPath, const char* fragmentPath);
    void use() const;
    void setInt(const std::string &name, int value) const;
    void setFloat(const std::string &name, float value) const;
    void setVec4(const std::string &name, const glm::vec4 &value) const;
    void setMat4(const std::string &name, const glm::mat4 &mat) const;
};
