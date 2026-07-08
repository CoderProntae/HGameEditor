#include "FileExplorerPanel.h"
#include "EditorContext.h"

#include <imgui.h>

namespace GameEditor {

FileExplorerPanel::FileExplorerPanel() {
    m_Root.name = "Proje";
    m_Root.isDirectory = true;

    FileNode assets;
    assets.name = "Assets";
    assets.isDirectory = true;

    FileNode models;
    models.name = "Models";
    models.isDirectory = true;
    models.children.push_back({"cube.fbx", false, {}});
    models.children.push_back({"sphere.fbx", false, {}});
    models.children.push_back({"cylinder.fbx", false, {}});

    FileNode textures;
    textures.name = "Textures";
    textures.isDirectory = true;
    textures.children.push_back({"brick_diffuse.png", false, {}});
    textures.children.push_back({"metal_rough.png", false, {}});
    textures.children.push_back({"wood_albedo.png", false, {}});
    textures.children.push_back({"grass_top.png", false, {}});

    FileNode materials;
    materials.name = "Materials";
    materials.isDirectory = true;
    materials.children.push_back({"M_Default.mat", false, {}});
    materials.children.push_back({"M_Metal.mat", false, {}});

    FileNode scripts;
    scripts.name = "Scripts";
    scripts.isDirectory = true;
    scripts.children.push_back({"PlayerController.cpp", false, {}});
    scripts.children.push_back({"CameraRig.cpp", false, {}});

    FileNode scenes;
    scenes.name = "Scenes";
    scenes.isDirectory = true;
    scenes.children.push_back({"MainLevel.scene", false, {}});
    scenes.children.push_back({"MainMenu.scene", false, {}});

    assets.children.push_back(models);
    assets.children.push_back(textures);
    assets.children.push_back(materials);
    assets.children.push_back(scripts);
    assets.children.push_back(scenes);

    m_Root.children.push_back(assets);
}

void FileExplorerPanel::DrawNode(const FileNode& node) {
    if (node.isDirectory) {
        ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_SpanAvailWidth;
        bool open = ImGui::TreeNodeEx(node.name.c_str(), flags, "%s", node.name.c_str());
        if (open) {
            for (const auto& child : node.children) {
                DrawNode(child);
            }
            ImGui::TreePop();
        }
    } else {
        ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen | ImGuiTreeNodeFlags_SpanAvailWidth;
        bool selected = (m_SelectedPath == node.name);
        if (selected) {
            flags |= ImGuiTreeNodeFlags_Selected;
        }
        ImGui::TreeNodeEx(node.name.c_str(), flags, "%s", node.name.c_str());
        if (ImGui::IsItemClicked()) {
            m_SelectedPath = node.name;
        }
    }
}

void FileExplorerPanel::OnImGuiRender(EditorContext& context, bool& isOpen) {
    (void)context;

    ImGui::Begin("Dosya Gezgini", &isOpen);

    ImGui::TextColored(ImVec4(0.6f, 0.85f, 1.0f, 1.0f), "PROJE KLASORU");
    ImGui::Separator();

    ImGui::BeginChild("FileTreeRegion", ImVec2(0.0f, 0.0f), false);
    DrawNode(m_Root);
    ImGui::EndChild();

    ImGui::End();
}

}
