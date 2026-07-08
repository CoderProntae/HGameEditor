#include "AssetsPanel.h"

#include <imgui.h>

namespace GameEditor {

void AssetsPanel::OnImGuiRender(EditorContext& context, bool& isOpen) {
    (void)context;

    ImGui::Begin("Varliklar", &isOpen);

    ImGui::TextColored(ImVec4(0.6f, 0.85f, 1.0f, 1.0f), "ILKEL NESNELER");
    ImGui::Separator();
    ImGui::Spacing();

    static const float cubeColor[3] = {0.85f, 0.55f, 0.25f};
    static const float cylinderColor[3] = {0.35f, 0.75f, 0.55f};
    static const float sphereColor[3] = {0.45f, 0.55f, 0.90f};

    DrawAssetItem("Kup", PrimitiveType::Cube, cubeColor);
    DrawAssetItem("Silindir", PrimitiveType::Cylinder, cylinderColor);
    DrawAssetItem("Kure", PrimitiveType::Sphere, sphereColor);

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::TextWrapped("Bir nesneyi Viewport alanina surukleyip birakarak sahneye ekleyebilirsiniz.");

    ImGui::End();
}

void AssetsPanel::DrawAssetItem(const char* label, PrimitiveType type, const float color[3]) {
    ImGui::PushID(label);

    ImVec2 size(ImGui::GetContentRegionAvail().x, 64.0f);
    ImVec2 cursor = ImGui::GetCursorScreenPos();

    ImGui::InvisibleButton("assetButton", size);
    bool hovered = ImGui::IsItemHovered();

    ImDrawList* drawList = ImGui::GetWindowDrawList();
    ImU32 bg = hovered ? IM_COL32(70, 74, 84, 255) : IM_COL32(52, 55, 63, 255);
    drawList->AddRectFilled(cursor, ImVec2(cursor.x + size.x, cursor.y + size.y), bg, 6.0f);
    drawList->AddRect(cursor, ImVec2(cursor.x + size.x, cursor.y + size.y), IM_COL32(90, 94, 104, 255), 6.0f);

    ImVec2 iconMin(cursor.x + 12.0f, cursor.y + 12.0f);
    ImVec2 iconMax(cursor.x + 52.0f, cursor.y + 52.0f);
    ImU32 iconColor = IM_COL32(
        static_cast<int>(color[0] * 255.0f),
        static_cast<int>(color[1] * 255.0f),
        static_cast<int>(color[2] * 255.0f),
        255);

    if (type == PrimitiveType::Cube) {
        drawList->AddRectFilled(iconMin, iconMax, iconColor, 4.0f);
    } else if (type == PrimitiveType::Sphere) {
        ImVec2 center((iconMin.x + iconMax.x) * 0.5f, (iconMin.y + iconMax.y) * 0.5f);
        drawList->AddCircleFilled(center, 20.0f, iconColor, 32);
    } else {
        drawList->AddRectFilled(ImVec2(iconMin.x + 6.0f, iconMin.y), ImVec2(iconMax.x - 6.0f, iconMax.y), iconColor, 10.0f);
    }

    drawList->AddText(ImVec2(cursor.x + 64.0f, cursor.y + 24.0f), IM_COL32(230, 230, 235, 255), label);

    if (ImGui::BeginDragDropSource(ImGuiDragDropFlags_SourceAllowNullID)) {
        PrimitiveType payload = type;
        ImGui::SetDragDropPayload("ASSET_PRIMITIVE", &payload, sizeof(PrimitiveType));
        ImGui::Text("%s Ekle", label);
        ImGui::EndDragDropSource();
    }

    ImGui::PopID();
    ImGui::Dummy(ImVec2(0.0f, 6.0f));
}

}
