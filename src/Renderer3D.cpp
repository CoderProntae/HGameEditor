#include "Renderer3D.h"
#include "EditorContext.h"
#include "Texture.h"

#include <glad/gl.h>
#include <glm/gtc/matrix_transform.hpp>

namespace GameEditor {

static const char* kVertexShaderSource = R"GLSL(
#version 330 core
layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aUV;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;

out vec3 vNormal;
out vec2 vUV;

void main() {
    vNormal = mat3(transpose(inverse(uModel))) * aNormal;
    vUV = aUV;
    gl_Position = uProjection * uView * uModel * vec4(aPosition, 1.0);
}
)GLSL";

static const char* kFragmentShaderSource = R"GLSL(
#version 330 core
in vec3 vNormal;
in vec2 vUV;

out vec4 FragColor;

uniform vec4 uColor;
uniform sampler2D uTexture;
uniform bool uUseTexture;
uniform bool uSelected;

void main() {
    vec3 normal = normalize(vNormal);
    vec3 lightDir = normalize(vec3(0.4, 0.9, 0.5));
    float diffuse = max(dot(normal, lightDir), 0.0);

    vec4 baseColor = uColor;
    if (uUseTexture) {
        baseColor = baseColor * texture(uTexture, vUV);
    }

    vec3 ambient = baseColor.rgb * 0.35;
    vec3 lit = ambient + baseColor.rgb * diffuse * 0.75;

    if (uSelected) {
        lit = mix(lit, vec3(1.0, 0.75, 0.2), 0.4);
    }

    FragColor = vec4(lit, baseColor.a);
}
)GLSL";

Renderer3D::Renderer3D()
    : m_FramebufferId(0), m_ColorTextureId(0), m_DepthRenderbufferId(0), m_Width(0), m_Height(0) {
    m_Shader = new Shader(kVertexShaderSource, kFragmentShaderSource);
    m_CubeMesh = Mesh::CreateCube();
    m_SphereMesh = Mesh::CreateSphere(24, 24);
    m_CylinderMesh = Mesh::CreateCylinder(32);
}

Renderer3D::~Renderer3D() {
    DestroyFramebuffer();
    delete m_CubeMesh;
    delete m_SphereMesh;
    delete m_CylinderMesh;
    delete m_Shader;
}

void Renderer3D::DestroyFramebuffer() {
    if (m_ColorTextureId != 0) {
        glDeleteTextures(1, &m_ColorTextureId);
        m_ColorTextureId = 0;
    }
    if (m_DepthRenderbufferId != 0) {
        glDeleteRenderbuffers(1, &m_DepthRenderbufferId);
        m_DepthRenderbufferId = 0;
    }
    if (m_FramebufferId != 0) {
        glDeleteFramebuffers(1, &m_FramebufferId);
        m_FramebufferId = 0;
    }
}

void Renderer3D::EnsureFramebuffer(int width, int height) {
    if (width <= 0 || height <= 0) {
        return;
    }

    if (width == m_Width && height == m_Height && m_FramebufferId != 0) {
        return;
    }

    DestroyFramebuffer();

    m_Width = width;
    m_Height = height;

    glGenFramebuffers(1, &m_FramebufferId);
    glBindFramebuffer(GL_FRAMEBUFFER, m_FramebufferId);

    glGenTextures(1, &m_ColorTextureId);
    glBindTexture(GL_TEXTURE_2D, m_ColorTextureId);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_ColorTextureId, 0);

    glGenRenderbuffers(1, &m_DepthRenderbufferId);
    glBindRenderbuffer(GL_RENDERBUFFER, m_DepthRenderbufferId);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width, height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, m_DepthRenderbufferId);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Renderer3D::Resize(int width, int height) {
    EnsureFramebuffer(width, height);
}

void Renderer3D::RenderScene(EditorContext& context, const Camera& camera, float aspectRatio, bool wireframe, int highlightedObjectId) {
    if (m_FramebufferId == 0) {
        return;
    }

    int previousViewport[4];
    glGetIntegerv(GL_VIEWPORT, previousViewport);

    glBindFramebuffer(GL_FRAMEBUFFER, m_FramebufferId);
    glViewport(0, 0, m_Width, m_Height);
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.10f, 0.11f, 0.13f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glPolygonMode(GL_FRONT_AND_BACK, wireframe ? GL_LINE : GL_FILL);

    m_Shader->Bind();
    m_Shader->SetMat4("uView", camera.GetViewMatrix());
    m_Shader->SetMat4("uProjection", camera.GetProjectionMatrix(aspectRatio));
    m_Shader->SetInt("uTexture", 0);

    for (auto& obj : context.GetSceneObjects()) {
        if (!obj.visible) {
            continue;
        }

        glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(obj.position[0], obj.position[1], obj.position[2]));
        model = glm::rotate(model, glm::radians(obj.rotation[2]), glm::vec3(0.0f, 0.0f, 1.0f));
        model = glm::rotate(model, glm::radians(obj.rotation[1]), glm::vec3(0.0f, 1.0f, 0.0f));
        model = glm::rotate(model, glm::radians(obj.rotation[0]), glm::vec3(1.0f, 0.0f, 0.0f));
        model = glm::scale(model, glm::vec3(obj.scale[0], obj.scale[1], obj.scale[2]));

        m_Shader->SetMat4("uModel", model);
        m_Shader->SetVec4("uColor", glm::vec4(obj.color[0], obj.color[1], obj.color[2], obj.color[3]));
        m_Shader->SetBool("uSelected", obj.id == highlightedObjectId);

        if (obj.hasTexture && !obj.texturePath.empty()) {
            unsigned int textureId = TextureManager::GetOrLoad(obj.texturePath);
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, textureId);
            m_Shader->SetBool("uUseTexture", true);
        } else {
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, TextureManager::GetWhiteTexture());
            m_Shader->SetBool("uUseTexture", false);
        }

        if (obj.type == PrimitiveType::Cube) {
            m_CubeMesh->Draw();
        } else if (obj.type == PrimitiveType::Sphere) {
            m_SphereMesh->Draw();
        } else {
            m_CylinderMesh->Draw();
        }
    }

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    m_Shader->Unbind();

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(previousViewport[0], previousViewport[1], previousViewport[2], previousViewport[3]);
}

unsigned int Renderer3D::GetColorTextureId() const {
    return m_ColorTextureId;
}

int Renderer3D::GetWidth() const {
    return m_Width;
}

int Renderer3D::GetHeight() const {
    return m_Height;
}

}
