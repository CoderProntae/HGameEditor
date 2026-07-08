#include "ViewportPanel.h"
#include "EditorContext.h"

#include <imgui.h>
#include <ImGuizmo.h>

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <cstdio>
#include <cmath>

namespace GameEditor {

static ImGuizmo::OPERATION GizmoModeToOperation(GizmoMode mode) {
    switch (mode) {
        case GizmoMode::Rotate: return ImGuizmo::ROTATE;
        case GizmoMode::Scale: return ImGuizmo::SCALE;
        default: return ImGuizmo::TRANSLATE;
    }
}

void ViewportPanel::DrawToolbar() {
    ImVec4 activeColor(0.25f, 0.55f, 0.85f, 1.0f);
    ImVec4 normalColor = ImGui::GetStyle().Colors[ImGuiCol_Button];

    bool isTranslate = (m_GizmoMode == GizmoMode::Translate);
    bool isRotate = (m_GizmoMode == GizmoMode::Rotate);
    bool isScale = (m_GizmoMode == GizmoMode::Scale);

    ImGui::PushStyleColor(ImGuiCol_Button, isTranslate ? activeColor : normalColor);
    if (ImGui::Button("Tasima")) {
        m_GizmoMode = GizmoMode::Translate;
    }
    ImGui::PopStyleColor();
    ImGui::SameLine();

    ImGui::PushStyleColor(ImGuiCol_Button, isRotate ? activeColor : normalColor);
    if (ImGui::Button("Rotasyon")) {
        m_GizmoMode = GizmoMode::Rotate;
    }
    ImGui::PopStyleColor();
    ImGui::SameLine();

    ImGui::PushStyleColor(ImGuiCol_Button, isScale ? activeColor : normalColor);
    if (ImGui::Button("Boyutlandirma")) {
        m_GizmoMode = GizmoMode::Scale;
    }
    ImGui::PopStyleColor();

    ImGui::SameLine();
    ImGui::Dummy(ImVec2(16.0f, 0.0f));
    ImGui::SameLine();

    bool is2D = (m_ViewMode == ViewMode::TwoD);
    bool is3D = (m_ViewMode == ViewMode::ThreeD);

    ImGui::PushStyleColor(ImGuiCol_Button, is2D ? activeColor : normalColor);
    if (ImGui::Button("2D Mod")) {
        m_ViewMode = ViewMode::TwoD;
    }
    ImGui::PopStyleColor();
    ImGui::SameLine();

    ImGui::PushStyleColor(ImGuiCol_Button, is3D ? activeColor : normalColor);
    if (ImGui::Button("3D Mod")) {
        m_ViewMode = ViewMode::ThreeD;
    }
    ImGui::PopStyleColor();

    ImGui::SameLine();
    ImGui::Dummy(ImVec2(16.0f, 0.0f));
    ImGui::SameLine();

    ImGui::Checkbox("Izgara", &m_ShowGrid);
    ImGui::SameLine();
    ImGui::Checkbox("Tel Kafes", &m_WireframeMode);

    if (m_ViewMode == ViewMode::TwoD) {
        ImGui::SameLine();
        ImGui::Dummy(ImVec2(16.0f, 0.0f));
        ImGui::SameLine();
        ImGui::PushItemWidth(140.0f);
        ImGui::SliderFloat("Yakinlastirma", &m_Zoom, 10.0f, 100.0f);
        ImGui::PopItemWidth();
    }
}

void ViewportPanel::DrawGrid2D(EditorContext& context, ImVec2 origin, ImVec2 size) {
    (void)context;

    ImDrawList* drawList = ImGui::GetWindowDrawList();
    drawList->AddRectFilled(origin, ImVec2(origin.x + size.x, origin.y + size.y), IM_COL32(30, 32, 38, 255));

    if (m_ShowGrid) {
        ImVec2 center(origin.x + size.x * 0.5f, origin.y + size.y * 0.5f);
        int lineCount = 60;
        for (int i = -lineCount; i <= lineCount; i++) {
            float x = center.x + i * m_Zoom;
            if (x >= origin.x && x <= origin.x + size.x) {
                ImU32 color = (i == 0) ? IM_COL32(120, 160, 220, 200) : IM_COL32(55, 58, 66, 255);
                drawList->AddLine(ImVec2(x, origin.y), ImVec2(x, origin.y + size.y), color, (i == 0) ? 2.0f : 1.0f);
            }
            float y = center.y + i * m_Zoom;
            if (y >= origin.y && y <= origin.y + size.y) {
                ImU32 color = (i == 0) ? IM_COL32(220, 120, 120, 200) : IM_COL32(55, 58, 66, 255);
                drawList->AddLine(ImVec2(origin.x, y), ImVec2(origin.x + size.x, y), color, (i == 0) ? 2.0f : 1.0f);
            }
        }
    }
}

void ViewportPanel::DrawSceneObjects2D(EditorContext& context, ImVec2 origin, ImVec2 size) {
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    ImVec2 center(origin.x + size.x * 0.5f, origin.y + size.y * 0.5f);

    for (auto& obj : context.GetSceneObjects()) {
        if (!obj.visible) {
            continue;
        }

        float screenX = center.x + obj.position[0] * m_Zoom;
        float screenY = center.y - obj.position[2] * m_Zoom;
        float radius = 14.0f * ((obj.scale[0] + obj.scale[2]) * 0.5f);
        if (radius < 4.0f) {
            radius = 4.0f;
        }

        ImU32 fillColor = IM_COL32(
            static_cast<int>(obj.color[0] * 255.0f),
            static_cast<int>(obj.color[1] * 255.0f),
            static_cast<int>(obj.color[2] * 255.0f),
            255);

        bool isSelected = (obj.id == context.GetSelectedId());
        ImU32 outlineColor = isSelected ? IM_COL32(255, 200, 60, 255) : IM_COL32(20, 20, 20, 180);
        float outlineThickness = isSelected ? 3.0f : 1.0f;

        if (obj.type == PrimitiveType::Cube) {
            ImVec2 pMin(screenX - radius, screenY - radius);
            ImVec2 pMax(screenX + radius, screenY + radius);
            drawList->AddRectFilled(pMin, pMax, fillColor, 3.0f);
            drawList->AddRect(pMin, pMax, outlineColor, 3.0f, 0, outlineThickness);
        } else if (obj.type == PrimitiveType::Sphere) {
            drawList->AddCircleFilled(ImVec2(screenX, screenY), radius, fillColor, 32);
            drawList->AddCircle(ImVec2(screenX, screenY), radius, outlineColor, 32, outlineThickness);
        } else {
            ImVec2 pMin(screenX - radius * 0.6f, screenY - radius);
            ImVec2 pMax(screenX + radius * 0.6f, screenY + radius);
            drawList->AddRectFilled(pMin, pMax, fillColor, radius * 0.5f);
            drawList->AddRect(pMin, pMax, outlineColor, radius * 0.5f, 0, outlineThickness);
        }

        if (isSelected) {
            const char* modeLabel = "T";
            if (m_GizmoMode == GizmoMode::Rotate) modeLabel = "R";
            else if (m_GizmoMode == GizmoMode::Scale) modeLabel = "S";
            drawList->AddText(ImVec2(screenX - 4.0f, screenY - radius - 18.0f), IM_COL32(255, 220, 120, 255), modeLabel);
        }

        drawList->AddText(ImVec2(screenX - radius, screenY + radius + 4.0f), IM_COL32(220, 220, 225, 255), obj.name.c_str());

        ImGui::SetCursorScreenPos(ImVec2(screenX - radius, screenY - radius));
        ImGui::PushID(obj.id);
        ImGui::InvisibleButton("objHitbox", ImVec2(radius * 2.0f, radius * 2.0f));

        if (ImGui::IsItemClicked()) {
            context.SelectObject(obj.id);
        }

        if (ImGui::IsItemActivated() && obj.id == context.GetSelectedId()) {
            context.PushUndoSnapshot();
            m_TransformDragActive = true;
            m_DraggingObjectId = obj.id;
        }

        if (ImGui::IsItemActive() && m_DraggingObjectId == obj.id) {
            ImVec2 delta = ImGui::GetIO().MouseDelta;
            if (m_GizmoMode == GizmoMode::Translate) {
                obj.position[0] += delta.x / m_Zoom;
                obj.position[2] -= delta.y / m_Zoom;
            } else if (m_GizmoMode == GizmoMode::Rotate) {
                obj.rotation[1] += delta.x * 0.6f;
            } else {
                float scaleDelta = -delta.y * 0.01f;
                obj.scale[0] = std::max(0.05f, obj.scale[0] + scaleDelta);
                obj.scale[1] = std::max(0.05f, obj.scale[1] + scaleDelta);
                obj.scale[2] = std::max(0.05f, obj.scale[2] + scaleDelta);
            }
        }

        if (ImGui::IsItemDeactivated() && m_DraggingObjectId == obj.id) {
            m_DraggingObjectId = -1;
            m_TransformDragActive = false;
        }

        ImGui::PopID();
    }
}

void ViewportPanel::HandleDragDrop2D(EditorContext& context, ImVec2 origin, ImVec2 size) {
    ImGui::SetCursorScreenPos(origin);
    ImGui::InvisibleButton("viewportDropTarget2D", size);

    if (ImGui::BeginDragDropTarget()) {
        if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("ASSET_PRIMITIVE")) {
            PrimitiveType type = *static_cast<const PrimitiveType*>(payload->Data);
            ImVec2 mousePos = ImGui::GetMousePos();
            ImVec2 center(origin.x + size.x * 0.5f, origin.y + size.y * 0.5f);
            float worldX = (mousePos.x - center.x) / m_Zoom;
            float worldZ = -(mousePos.y - center.y) / m_Zoom;
            context.AddObject(type, worldX, 0.0f, worldZ);
        }
        ImGui::EndDragDropTarget();
    }
}

void ViewportPanel::HandleDragDrop3D(EditorContext& context, ImVec2 origin, ImVec2 size, float aspectRatio) {
    ImGui::SetCursorScreenPos(origin);
    ImGui::InvisibleButton("viewportDropTarget3D", size);

    if (ImGui::BeginDragDropTarget()) {
        if (const ImGuiPayload* payload = ImGui::AcceptDragDropPayload("ASSET_PRIMITIVE")) {
            PrimitiveType type = *static_cast<const PrimitiveType*>(payload->Data);

            ImVec2 mousePos = ImGui::GetMousePos();
            float ndcX = ((mousePos.x - origin.x) / size.x) * 2.0f - 1.0f;
            float ndcY = 1.0f - ((mousePos.y - origin.y) / size.y) * 2.0f;

            glm::mat4 view = m_Camera.GetViewMatrix();
            glm::mat4 projection = m_Camera.GetProjectionMatrix(aspectRatio);
            glm::mat4 inverseViewProjection = glm::inverse(projection * view);

            glm::vec4 nearPoint = inverseViewProjection * glm::vec4(ndcX, ndcY, -1.0f, 1.0f);
            glm::vec4 farPoint = inverseViewProjection * glm::vec4(ndcX, ndcY, 1.0f, 1.0f);
            nearPoint /= nearPoint.w;
            farPoint /= farPoint.w;

            glm::vec3 rayOrigin = glm::vec3(nearPoint);
            glm::vec3 rayDir = glm::normalize(glm::vec3(farPoint) - glm::vec3(nearPoint));

            float worldX = 0.0f;
            float worldZ = 0.0f;
            if (std::fabs(rayDir.y) > 0.0001f) {
                float t = -rayOrigin.y / rayDir.y;
                worldX = rayOrigin.x + rayDir.x * t;
                worldZ = rayOrigin.z + rayDir.z * t;
            }

            context.AddObject(type, worldX, 0.5f, worldZ);
        }
        ImGui::EndDragDropTarget();
    }
}

void ViewportPanel::RenderViewport2D(EditorContext& context, ImVec2 origin, ImVec2 size) {
    DrawGrid2D(context, origin, size);
    DrawSceneObjects2D(context, origin, size);
    HandleDragDrop2D(context, origin, size);

    ImDrawList* drawList = ImGui::GetWindowDrawList();
    char info[160];
    std::snprintf(info, sizeof(info), "2D Ust Gorunum | Nesne Sayisi: %d", static_cast<int>(context.GetSceneObjects().size()));
    drawList->AddText(ImVec2(origin.x + 12.0f, origin.y + size.y - 24.0f), IM_COL32(180, 180, 190, 255), info);
}

void ViewportPanel::RenderViewport3D(EditorContext& context, ImVec2 origin, ImVec2 size) {
    float aspectRatio = size.x / size.y;

    m_Renderer3D.Resize(static_cast<int>(size.x), static_cast<int>(size.y));
    m_Renderer3D.RenderScene(context, m_Camera, aspectRatio, m_WireframeMode, context.GetSelectedId());

    ImGui::SetCursorScreenPos(origin);
    ImGui::Image(
        static_cast<ImTextureID>(static_cast<intptr_t>(m_Renderer3D.GetColorTextureId())),
        size,
        ImVec2(0.0f, 1.0f),
        ImVec2(1.0f, 0.0f));

    bool isImageHovered = ImGui::IsItemHovered();

    if (isImageHovered && ImGui::IsMouseDragging(ImGuiMouseButton_Right)) {
        ImVec2 delta = ImGui::GetIO().MouseDelta;
        m_Camera.Orbit(delta.x * 0.35f, -delta.y * 0.35f);
    }

    if (isImageHovered) {
        float wheel = ImGui::GetIO().MouseWheel;
        if (wheel != 0.0f) {
            m_Camera.Zoom(-wheel * 1.2f);
        }
    }

    HandleDragDrop3D(context, origin, size, aspectRatio);

    SceneObject* selected = context.GetSelectedObject();
    if (selected != nullptr) {
        ImGuizmo::SetOrthographic(false);
        ImGuizmo::SetDrawlist();
        ImGuizmo::SetRect(origin.x, origin.y, size.x, size.y);

        glm::mat4 view = m_Camera.GetViewMatrix();
        glm::mat4 projection = m_Camera.GetProjectionMatrix(aspectRatio);

        float translationArray[3] = {selected->position[0], selected->position[1], selected->position[2]};
        float rotationArray[3] = {selected->rotation[0], selected->rotation[1], selected->rotation[2]};
        float scaleArray[3] = {selected->scale[0], selected->scale[1], selected->scale[2]};

        float matrix[16];
        ImGuizmo::RecomposeMatrixFromComponents(translationArray, rotationArray, scaleArray, matrix);

        ImGuizmo::OPERATION operation = GizmoModeToOperation(m_GizmoMode);
        bool changed = ImGuizmo::Manipulate(
            glm::value_ptr(view),
            glm::value_ptr(projection),
            operation,
            ImGuizmo::WORLD,
            matrix);

        bool isUsingNow = ImGuizmo::IsUsing();
        if (isUsingNow && !m_GizmoWasUsing) {
            context.PushUndoSnapshot();
        }
        m_GizmoWasUsing = isUsingNow;

        if (changed) {
            float outTranslation[3];
            float outRotation[3];
            float outScale[3];
            ImGuizmo::DecomposeMatrixToComponents(matrix, outTranslation, outRotation, outScale);

            selected->position[0] = outTranslation[0];
            selected->position[1] = outTranslation[1];
            selected->position[2] = outTranslation[2];

            selected->rotation[0] = outRotation[0];
            selected->rotation[1] = outRotation[1];
            selected->rotation[2] = outRotation[2];

            selected->scale[0] = outScale[0];
            selected->scale[1] = outScale[1];
            selected->scale[2] = outScale[2];
        }
    }

    ImDrawList* drawList = ImGui::GetWindowDrawList();
    char info[200];
    std::snprintf(
        info,
        sizeof(info),
        "3D Mod | Sag Tik: Kamera Dondur | Tekerlek: Yakinlastir | Nesne Sayisi: %d",
        static_cast<int>(context.GetSceneObjects().size()));
    drawList->AddText(ImVec2(origin.x + 12.0f, origin.y + size.y - 24.0f), IM_COL32(200, 200, 210, 255), info);
}

void ViewportPanel::OnImGuiRender(EditorContext& context, bool& isOpen) {
    ImGui::Begin("Viewport", &isOpen, ImGuiWindowFlags_NoScrollbar);

    DrawToolbar();
    ImGui::Separator();

    ImVec2 origin = ImGui::GetCursorScreenPos();
    ImVec2 size = ImGui::GetContentRegionAvail();

    if (size.x > 4.0f && size.y > 4.0f) {
        if (m_ViewMode == ViewMode::ThreeD) {
            RenderViewport3D(context, origin, size);
        } else {
            RenderViewport2D(context, origin, size);
        }
    }

    ImGui::End();
}

}
