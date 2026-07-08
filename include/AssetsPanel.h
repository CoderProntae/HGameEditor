#pragma once

#include "Panel.h"
#include "EditorContext.h"

namespace GameEditor {

class AssetsPanel : public Panel {
public:
    void OnImGuiRender(EditorContext& context, bool& isOpen) override;

private:
    void DrawAssetItem(const char* label, PrimitiveType type, const float color[3]);
};

}
