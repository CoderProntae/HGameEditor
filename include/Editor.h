#pragma once

#include "EditorContext.h"
#include "AssetsPanel.h"
#include "InspectorPanel.h"
#include "FileExplorerPanel.h"
#include "ViewportPanel.h"

#include <functional>

namespace GameEditor {

class Editor {
public:
    Editor();
    void OnImGuiRender();
    void SetExitCallback(const std::function<void()>& callback);

private:
    void RenderDockspace();
    void RenderMenuBar();
    void RenderAboutPopup();
    void SetupInitialLayout(unsigned int dockspaceId);

    void HandleNewScene();
    void HandleOpenScene();
    void HandleSaveScene();
    void HandleSaveSceneAs();

    EditorContext m_Context;
    AssetsPanel m_AssetsPanel;
    InspectorPanel m_InspectorPanel;
    FileExplorerPanel m_FileExplorerPanel;
    ViewportPanel m_ViewportPanel;

    bool m_FirstFrame = true;
    bool m_ShowAssets = true;
    bool m_ShowInspector = true;
    bool m_ShowFileExplorer = true;
    bool m_ShowViewport = true;
    bool m_RequestAboutPopup = false;

    std::function<void()> m_ExitCallback;
};

}
