#pragma once

#include "Panel.h"

#include <string>
#include <vector>

namespace GameEditor {

struct FileNode {
    std::string name;
    bool isDirectory;
    std::vector<FileNode> children;
};

class FileExplorerPanel : public Panel {
public:
    FileExplorerPanel();
    void OnImGuiRender(EditorContext& context, bool& isOpen) override;

private:
    void DrawNode(const FileNode& node);

    FileNode m_Root;
    std::string m_SelectedPath;
};

}
