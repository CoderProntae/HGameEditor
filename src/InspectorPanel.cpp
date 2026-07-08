#include "InspectorPanel.h"
#include "EditorContext.h"

#include <imgui.h>
#include <tinyfiledialogs.h>

#include <cstring>

namespace GameEditor {

void InspectorPanel::OnImGuiRender(EditorContext& context, bool& isOpen) {
    ImGui::Begin("Ozellikler", &isOpen);

    SceneObject* selected = context.GetSelectedObject();

    if (!selected) {
        ImGui::TextDisabled("Secili bir nesne bulunmuyor.");
        ImGui::TextWrapped("Viewport uzerindeki bir nesneye tiklayarak ozelliklerini goruntuleyebilirsiniz.");
        ImGui::End();
        return;
    }

    ImGui::TextColored(ImVec4(0.6f, 0.85f, 1.0f, 1.0f), "NESNE BILGISI");
    ImGui::Separator();

    std::strncpy(m_NameBuffer, selected->name.c_str(), sizeof(m_NameBuffer) - 1);
    m_NameBuffer[sizeof(m_NameBuffer) - 1] = '\0';
    if (ImGui::IsWindowAppearing()) {
    }
    if (ImGui::InputText("Isim", m_NameBuffer, sizeof(m_NameBuffer))) {
        if (ImGui::IsItemActivated()) {
            context.PushUndoSnapshot();
        }
        selected->name = std::string(m_NameBuffer);
    }

    ImGui::Text("Tip: %s", PrimitiveTypeToString(selected->type).c_str());
    ImGui::Text("ID: %d", selected->id);

    ImGui::Spacing();
    ImGui::TextColored(ImVec4(0.6f, 0.85f, 1.0f, 1.0f), "DONUSUM (TRANSFORM)");
    ImGui::Separator();

    ImGui::Text("Konum");
    ImGui::PushItemWidth(80.0f);
    if (ImGui::DragFloat("X##pos", &selected->position[0], 0.1f)) {
    }
    if (ImGui::IsItemActivated()) context.PushUndoSnapshot();
    ImGui::SameLine();
    if (ImGui::DragFloat("Y##pos", &selected->position[1], 0.1f)) {
    }
    if (ImGui::IsItemActivated()) context.PushUndoSnapshot();
    ImGui::SameLine();
    if (ImGui::DragFloat("Z##pos", &selected->position[2], 0.1f)) {
    }
    if (ImGui::IsItemActivated()) context.PushUndoSnapshot();
    ImGui::PopItemWidth();

    ImGui::Spacing();
    ImGui::Text("Rotasyon");
    ImGui::PushItemWidth(80.0f);
    ImGui::DragFloat("X##rot", &selected->rotation[0], 0.5f);
    if (ImGui::IsItemActivated()) context.PushUndoSnapshot();
    ImGui::SameLine();
    ImGui::DragFloat("Y##rot", &selected->rotation[1], 0.5f);
    if (ImGui::IsItemActivated()) context.PushUndoSnapshot();
    ImGui::SameLine();
    ImGui::DragFloat("Z##rot", &selected->rotation[2], 0.5f);
    if (ImGui::IsItemActivated()) context.PushUndoSnapshot();
    ImGui::PopItemWidth();

    ImGui::Spacing();
    ImGui::Text("Boyut");
    ImGui::PushItemWidth(80.0f);
    ImGui::DragFloat("X##scale", &selected->scale[0], 0.05f, 0.01f, 100.0f);
    if (ImGui::IsItemActivated()) context.PushUndoSnapshot();
    ImGui::SameLine();
    ImGui::DragFloat("Y##scale", &selected->scale[1], 0.05f, 0.01f, 100.0f);
    if (ImGui::IsItemActivated()) context.PushUndoSnapshot();
    ImGui::SameLine();
    ImGui::DragFloat("Z##scale", &selected->scale[2], 0.05f, 0.01f, 100.0f);
    if (ImGui::IsItemActivated()) context.PushUndoSnapshot();
    ImGui::PopItemWidth();

    ImGui::Spacing();
    ImGui::TextColored(ImVec4(0.6f, 0.85f, 1.0f, 1.0f), "GORUNUM");
    ImGui::Separator();

    if (ImGui::Checkbox("Gorunur", &selected->visible)) {
        context.PushUndoSnapshot();
    }

    if (ImGui::ColorEdit4("Renk", selected->color)) {
    }
    if (ImGui::IsItemActivated()) context.PushUndoSnapshot();

    ImGui::Spacing();
    ImGui::TextColored(ImVec4(0.6f, 0.85f, 1.0f, 1.0f), "TEKSTUR");
    ImGui::Separator();

    ImGui::TextWrapped("Yol: %s", selected->texturePath.empty() ? "(atanmadi)" : selected->texturePath.c_str());

    if (ImGui::Button("Gozat...", ImVec2(-1.0f, 0.0f))) {
        const char* filterPatterns[6] = {"*.png", "*.jpg", "*.jpeg", "*.bmp", "*.tga", "*.dds"};
        const char* selectedFile = tinyfd_openFileDialog(
            "Tekstur Dosyasi Sec",
            "",
            6,
            filterPatterns,
            "Resim Dosyalari",
            0);

        if (selectedFile != nullptr) {
            context.PushUndoSnapshot();
            selected->texturePath = std::string(selectedFile);
            selected->hasTexture = true;
        }
    }

    if (selected->hasTexture && !selected->texturePath.empty()) {
        ImGui::SameLine();
        if (ImGui::Button("Kaldir")) {
            context.PushUndoSnapshot();
            selected->texturePath.clear();
            selected->hasTexture = false;
        }
    }

    if (selected->hasTexture) {
        ImGui::TextColored(ImVec4(0.5f, 0.9f, 0.5f, 1.0f), "Tekstur atandi.");
    } else {
        ImGui::TextDisabled("Tekstur atanmadi.");
    }

    ImGui::Spacing();
    ImGui::Separator();

    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.70f, 0.20f, 0.20f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.85f, 0.25f, 0.25f, 1.0f));
    if (ImGui::Button("Nesneyi Sil", ImVec2(-1.0f, 0.0f))) {
        int idToRemove = selected->id;
        context.RemoveObject(idToRemove);
    }
    ImGui::PopStyleColor(2);

    ImGui::End();
}

}
