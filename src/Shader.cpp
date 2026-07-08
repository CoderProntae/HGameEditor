#include "Shader.h"

#include <glad/gl.h>
#include <glm/gtc/type_ptr.hpp>

#include <cstdio>
#include <vector>

namespace GameEditor {

Shader::Shader(const char* vertexSource, const char* fragmentSource) {
    unsigned int vertexStage = CompileShaderStage(GL_VERTEX_SHADER, vertexSource);
    unsigned int fragmentStage = CompileShaderStage(GL_FRAGMENT_SHADER, fragmentSource);

    m_ProgramId = glCreateProgram();
    glAttachShader(m_ProgramId, vertexStage);
    glAttachShader(m_ProgramId, fragmentStage);
    glLinkProgram(m_ProgramId);

    int success = 0;
    glGetProgramiv(m_ProgramId, GL_LINK_STATUS, &success);
    if (!success) {
        int length = 0;
        glGetProgramiv(m_ProgramId, GL_INFO_LOG_LENGTH, &length);
        std::vector<char> log(static_cast<size_t>(length) + 1);
        glGetProgramInfoLog(m_ProgramId, length, nullptr, log.data());
        std::fprintf(stderr, "Shader link hatasi: %s\n", log.data());
    }

    glDeleteShader(vertexStage);
    glDeleteShader(fragmentStage);
}

Shader::~Shader() {
    glDeleteProgram(m_ProgramId);
}

unsigned int Shader::CompileShaderStage(unsigned int stageType, const char* source) {
    unsigned int shader = glCreateShader(stageType);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    int success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        int length = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
        std::vector<char> log(static_cast<size_t>(length) + 1);
        glGetShaderInfoLog(shader, length, nullptr, log.data());
        std::fprintf(stderr, "Shader derleme hatasi: %s\n", log.data());
    }

    return shader;
}

void Shader::Bind() const {
    glUseProgram(m_ProgramId);
}

void Shader::Unbind() const {
    glUseProgram(0);
}

void Shader::SetMat4(const char* name, const glm::mat4& value) const {
    int location = glGetUniformLocation(m_ProgramId, name);
    glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(value));
}

void Shader::SetVec3(const char* name, const glm::vec3& value) const {
    int location = glGetUniformLocation(m_ProgramId, name);
    glUniform3fv(location, 1, glm::value_ptr(value));
}

void Shader::SetVec4(const char* name, const glm::vec4& value) const {
    int location = glGetUniformLocation(m_ProgramId, name);
    glUniform4fv(location, 1, glm::value_ptr(value));
}

void Shader::SetInt(const char* name, int value) const {
    int location = glGetUniformLocation(m_ProgramId, name);
    glUniform1i(location, value);
}

void Shader::SetBool(const char* name, bool value) const {
    int location = glGetUniformLocation(m_ProgramId, name);
    glUniform1i(location, value ? 1 : 0);
}

}
