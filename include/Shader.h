#pragma once

#include <glm/glm.hpp>

namespace GameEditor {

class Shader {
public:
    Shader(const char* vertexSource, const char* fragmentSource);
    ~Shader();

    void Bind() const;
    void Unbind() const;

    void SetMat4(const char* name, const glm::mat4& value) const;
    void SetVec3(const char* name, const glm::vec3& value) const;
    void SetVec4(const char* name, const glm::vec4& value) const;
    void SetInt(const char* name, int value) const;
    void SetBool(const char* name, bool value) const;

private:
    unsigned int CompileShaderStage(unsigned int stageType, const char* source);

    unsigned int m_ProgramId;
};

}
