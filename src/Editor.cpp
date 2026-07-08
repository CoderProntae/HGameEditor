#include "Editor.h"

#include <imgui.h>
#include <imgui_internal.h>
#include <tinyfiledialogs.h>

namespace GameEditor {

Editor::Editor() {
}

void Editor::SetExitCallback(const std::function<void()>& callback) {
    m_ExitCallback = callback;
}

void Editor::HandleNewScene() {
    m_Context.NewScene();
}

void Editor::HandleOpenScene() {
    const char* filterPatterns[1] = {"*.gescene"};
    const char* path = tinyfd_openFileDialog("Sahne Ac", "", 1, filterPatterns, "Sahne Dosyasi", 0);
    if (path != nullptr) {
        m_Context.LoadSceneFromFile(std::string(path));
    }
}

void Editor::HandleSaveScene() {
    if (!m_Context.currentScenePath.empty()) {
        m_Context.SaveSceneToFile(m_Context.currentScenePath);
    } else {
        HandleSaveSceneAs();
    }
}

void Editor::HandleSaveSceneAs() {
    const char* filterPatterns[1] = {"*.gescene"};
    const char* path = tinyfd_saveFileDialog("Sahneyi Kaydet", "sahne.gescene", 1, filterPatterns, "Sahne Dosyasi");
    if (path != nullptr) {
        m_Context.SaveSceneToFile(std::string(path));
    }
}

void Editor::RenderMenuBar() {
    if (ImGui::BeginMenuBar()) {
        if (ImGui::BeginMenu("Dosya")) {
            if (ImGui::MenuItem("Yeni Sahne")) {
                HandleNewScene();
            }
            if (ImGui::MenuItem("Sahneyi Ac")) {
                HandleOpenScene();
            }
            if (ImGui::MenuItem("Kaydet")) {
                HandleSaveScene();
            }
            if (ImGui::MenuItem("Farkli Kaydet")) {
                HandleSaveSceneAs();
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Cikis")) {
                if (m_ExitCallback) {
                    m_ExitCallback();
                }
            }
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Duzen")) {
            if (ImGui::MenuItem("Geri Al", "Ctrl+Z", false, m_Context.CanUndo())) {
                m_Context.Undo();
            }
            if (ImGui::MenuItem("Yinele", "Ctrl+Y", false, m_Context.CanRedo())) {
                m_Context.Redo();
            }
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Pencere")) {
            ImGui::MenuItem("Varliklar", nullptr, &m_ShowAssets);
            ImGui::MenuItem("Ozellikler", nullptr, &m_ShowInspector);
            ImGui::MenuItem("Dosya Gezgini", nullptr, &m_ShowFileExplorer);
            ImGui::MenuItem("Viewport", nullptr, &m_ShowViewport);
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Yardim")) {
            if (ImGui::MenuItem("Hakkinda")) {
                m_RequestAboutPopup = true;
            }
            ImGui::EndMenu();
        }

        ImGui::SameLine(ImGui::GetWindowWidth() - 260.0f);
        ImGui::TextDisabled("%s", m_Context.statusMessage.c_str());

        ImGui::EndMenuBar();
    }

    ImGuiIO& io = ImGui::GetIO();
    if (io.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_Z, false)) {
        if (m_Context.CanUndo()) {
            m_Context.Undo();
        }
    }
    if (io.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_Y, false)) {
        if (m_Context.CanRedo()) {
            m_Context.Redo();
        }
    }
}

void Editor::RenderAboutPopup() {
    if (m_RequestAboutPopup) {
        ImGui::OpenPopup("Hakkinda Penceresi");
        m_RequestAboutPopup = false;
    }

    ImGui::SetNextWindowSize(ImVec2(420.0f, 0.0f), ImGuiCond_Appearing);
    if (ImGui::BeginPopupModal("Hakkinda Penceresi", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::TextColored(ImVec4(0.6f, 0.85f, 1.0f, 1.0f), "Oyun Motoru Editoru");
        ImGui::Separator();
        ImGui::TextWrapped("C++17 ve Dear ImGui (docking) kullanilarak gelistirilmis modul temelli bir oyun motoru duzenleyicisidir.");
        ImGui::Spacing();
        ImGui::BulletText("Gercek zamanli 3D render: OpenGL 3.3, GLAD, GLM");
        ImGui::BulletText("Gizmo tabanli tasima, rotasyon ve boyutlandirma: ImGuizmo");
        ImGui::BulletText("Native dosya sec/kaydet pencereleri: tinyfiledialogs");
        ImGui::BulletText("Geri al / yinele destegi");
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::TextDisabled("Surum 1.0");

        ImGui::Spacing();
        if (ImGui::Button("Kapat", ImVec2(-1.0f, 0.0f))) {
            ImGui::CloseCurrentPopup();
        }

        ImGui::EndPopup();
    }
}

void Editor::SetupInitialLayout(unsigned int dockspaceId) {
    ImGui::DockBuilderRemoveNode(dockspaceId);
    ImGui::DockBuilderAddNode(dockspaceId, ImGuiDockNodeFlags_DockSpace);
    ImGui::DockBuilderSetNodeSize(dockspaceId, ImGui::GetMainViewport()->Size);

    ImGuiID dockMain = dockspaceId;
    ImGuiID dockLeft = ImGui::DockBuilderSplitNode(dockMain, ImGuiDir_Left, 0.18f, nullptr, &dockMain);
    ImGuiID dockRight = ImGui::DockBuilderSplitNode(dockMain, ImGuiDir_Right, 0.22f, nullptr, &dockMain);
    ImGuiID dockBottom = ImGui::DockBuilderSplitNode(dockMain, ImGuiDir_Down, 0.28f, nullptr, &dockMain);

    ImGui::DockBuilderDockWindow("Varliklar", dockLeft);
    ImGui::DockBuilderDockWindow("Ozellikler", dockRight);
    ImGui::DockBuilderDockWindow("Dosya Gezgini", dockBottom);
    ImGui::DockBuilderDockWindow("Viewport", dockMain);

    ImGui::DockBuilderFinish(dockspaceId);
}

void Editor::RenderDockspace() {
    ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);
    ImGui::SetNextWindowViewport(viewport->ID);

    ImGuiWindowFlags windowFlags = ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoDocking;
    windowFlags |= ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize;
    windowFlags |= ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus;

    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));

    ImGui::Begin("EditorRoot", nullptr, windowFlags);
    ImGui::PopStyleVar(3);

    RenderMenuBar();
    RenderAboutPopup();

    ImGuiID dockspaceId = ImGui::GetID("EditorDockspace");
    ImGui::DockSpace(dockspaceId, ImVec2(0.0f, 0.0f), ImGuiDockNodeFlags_None);

    if (m_FirstFrame) {
        SetupInitialLayout(dockspaceId);
        m_FirstFrame = false;
    }

    ImGui::End();
}

void Editor::OnImGuiRender() {
    RenderDockspace();

    if (m_ShowAssets) {
        m_AssetsPanel.OnImGuiRender(m_Context, m_ShowAssets);
    }
    if (m_ShowInspector) {
        m_InspectorPanel.OnImGuiRender(m_Context, m_ShowInspector);
    }
    if (m_ShowFileExplorer) {
        m_FileExplorerPanel.OnImGuiRender(m_Context, m_ShowFileExplorer);
    }
    if (m_ShowViewport) {
        m_ViewportPanel.OnImGuiRender(m_Context, m_ShowViewport);
    }
}

}
