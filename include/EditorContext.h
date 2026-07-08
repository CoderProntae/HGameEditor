#pragma once

#include <string>
#include <vector>

namespace GameEditor {

enum class PrimitiveType {
    Cube,
    Cylinder,
    Sphere
};

inline std::string PrimitiveTypeToString(PrimitiveType type) {
    switch (type) {
        case PrimitiveType::Cube: return "Kup";
        case PrimitiveType::Cylinder: return "Silindir";
        case PrimitiveType::Sphere: return "Kure";
    }
    return "Bilinmeyen";
}

inline PrimitiveType PrimitiveTypeFromInt(int value) {
    switch (value) {
        case 1: return PrimitiveType::Cylinder;
        case 2: return PrimitiveType::Sphere;
        default: return PrimitiveType::Cube;
    }
}

struct SceneObject {
    int id = -1;
    std::string name;
    PrimitiveType type = PrimitiveType::Cube;
    float position[3] = {0.0f, 0.0f, 0.0f};
    float rotation[3] = {0.0f, 0.0f, 0.0f};
    float scale[3] = {1.0f, 1.0f, 1.0f};
    std::string texturePath;
    bool hasTexture = false;
    bool visible = true;
    float color[4] = {0.65f, 0.65f, 0.70f, 1.0f};
};

struct SceneSnapshot {
    std::vector<SceneObject> objects;
    int selectedId = -1;
    int nextObjectId = 1;
};

class EditorContext {
public:
    EditorContext();

    int AddObject(PrimitiveType type, float x, float y, float z);
    void RemoveObject(int id);
    void SelectObject(int id);

    SceneObject* GetSelectedObject();
    SceneObject* FindObject(int id);

    std::vector<SceneObject>& GetSceneObjects();
    int GetSelectedId() const;

    void NewScene();
    bool SaveSceneToFile(const std::string& path);
    bool LoadSceneFromFile(const std::string& path);

    void PushUndoSnapshot();
    void Undo();
    void Redo();
    bool CanUndo() const;
    bool CanRedo() const;

    std::string projectRootPath;
    std::string currentScenePath;
    std::string statusMessage;

private:
    SceneSnapshot CaptureSnapshot() const;
    void ApplySnapshot(const SceneSnapshot& snapshot);

    std::vector<SceneObject> m_SceneObjects;
    int m_NextObjectId;
    int m_SelectedObjectId;

    std::vector<SceneSnapshot> m_UndoStack;
    std::vector<SceneSnapshot> m_RedoStack;
};

}
