#pragma once

#include "Panel.h"

namespace GameEditor {

class InspectorPanel : public Panel {
public:
    void OnImGuiRender(EditorContext& context, bool& isOpen) override;

private:
    char m_NameBuffer[128] = "";
};

}
