#pragma once

#include "Panel.h"
#include "Renderer3D.h"
#include "Camera.h"

#include <imgui.h>

namespace GameEditor {

enum class GizmoMode {
    Translate,
    Rotate,
    Scale
};

enum class ViewMode {
    TwoD,
    ThreeD
};

class ViewportPanel : public Panel {
public:
    void OnImGuiRender(EditorContext& context, bool& isOpen) override;

private:
    void DrawToolbar();
    void RenderViewport2D(EditorContext& context, ImVec2 origin, ImVec2 size);
    void RenderViewport3D(EditorContext& context, ImVec2 origin, ImVec2 size);

    void DrawGrid2D(EditorContext& context, ImVec2 origin, ImVec2 size);
    void DrawSceneObjects2D(EditorContext& context, ImVec2 origin, ImVec2 size);
    void HandleDragDrop2D(EditorContext& context, ImVec2 origin, ImVec2 size);
    void HandleDragDrop3D(EditorContext& context, ImVec2 origin, ImVec2 size, float aspectRatio);

    GizmoMode m_GizmoMode = GizmoMode::Translate;
    ViewMode m_ViewMode = ViewMode::ThreeD;
    bool m_WireframeMode = false;
    bool m_ShowGrid = true;
    float m_Zoom = 30.0f;

    Renderer3D m_Renderer3D;
    Camera m_Camera;
    bool m_GizmoWasUsing = false;

    int m_DraggingObjectId = -1;
    bool m_TransformDragActive = false;
};

}
