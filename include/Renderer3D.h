#pragma once

#include "Camera.h"
#include "Mesh.h"
#include "Shader.h"

namespace GameEditor {

class EditorContext;

class Renderer3D {
public:
    Renderer3D();
    ~Renderer3D();

    void Resize(int width, int height);
    void RenderScene(EditorContext& context, const Camera& camera, float aspectRatio, bool wireframe, int highlightedObjectId);

    unsigned int GetColorTextureId() const;
    int GetWidth() const;
    int GetHeight() const;

private:
    void EnsureFramebuffer(int width, int height);
    void DestroyFramebuffer();

    unsigned int m_FramebufferId;
    unsigned int m_ColorTextureId;
    unsigned int m_DepthRenderbufferId;
    int m_Width;
    int m_Height;

    Shader* m_Shader;
    Mesh* m_CubeMesh;
    Mesh* m_SphereMesh;
    Mesh* m_CylinderMesh;
};

}
