#pragma once

namespace GameEditor {

class EditorContext;

class Panel {
public:
    virtual ~Panel() = default;
    virtual void OnImGuiRender(EditorContext& context, bool& isOpen) = 0;
};

}
