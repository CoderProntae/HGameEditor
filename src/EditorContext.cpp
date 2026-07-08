#include "EditorContext.h"

#include <algorithm>
#include <fstream>
#include <sstream>

namespace GameEditor {

static const size_t kMaxUndoLevels = 60;
static const char* kSceneHeader = "GEE_SCENE_V1";

EditorContext::EditorContext()
    : m_NextObjectId(1), m_SelectedObjectId(-1) {
    projectRootPath = "Assets/";
    currentScenePath.clear();
    statusMessage = "Hazir";
}

int EditorContext::AddObject(PrimitiveType type, float x, float y, float z) {
    PushUndoSnapshot();

    SceneObject obj;
    obj.id = m_NextObjectId++;
    obj.type = type;
    obj.name = PrimitiveTypeToString(type) + "_" + std::to_string(obj.id);
    obj.position[0] = x;
    obj.position[1] = y;
    obj.position[2] = z;

    m_SceneObjects.push_back(obj);
    m_SelectedObjectId = obj.id;
    statusMessage = obj.name + " sahneye eklendi";
    return obj.id;
}

void EditorContext::RemoveObject(int id) {
    PushUndoSnapshot();

    m_SceneObjects.erase(
        std::remove_if(m_SceneObjects.begin(), m_SceneObjects.end(),
            [id](const SceneObject& o) { return o.id == id; }),
        m_SceneObjects.end());

    if (m_SelectedObjectId == id) {
        m_SelectedObjectId = -1;
    }

    statusMessage = "Nesne silindi";
}

void EditorContext::SelectObject(int id) {
    m_SelectedObjectId = id;
}

SceneObject* EditorContext::GetSelectedObject() {
    return FindObject(m_SelectedObjectId);
}

SceneObject* EditorContext::FindObject(int id) {
    for (auto& obj : m_SceneObjects) {
        if (obj.id == id) {
            return &obj;
        }
    }
    return nullptr;
}

std::vector<SceneObject>& EditorContext::GetSceneObjects() {
    return m_SceneObjects;
}

int EditorContext::GetSelectedId() const {
    return m_SelectedObjectId;
}

void EditorContext::NewScene() {
    PushUndoSnapshot();
    m_SceneObjects.clear();
    m_SelectedObjectId = -1;
    m_NextObjectId = 1;
    currentScenePath.clear();
    statusMessage = "Yeni sahne olusturuldu";
}

bool EditorContext::SaveSceneToFile(const std::string& path) {
    std::ofstream file(path, std::ios::out | std::ios::trunc);
    if (!file.is_open()) {
        statusMessage = "Sahne kaydedilemedi: " + path;
        return false;
    }

    file << kSceneHeader << "\n";
    file << m_SceneObjects.size() << "\n";

    for (const auto& obj : m_SceneObjects) {
        file << obj.id << "|"
             << static_cast<int>(obj.type) << "|"
             << obj.name << "|"
             << obj.position[0] << "|" << obj.position[1] << "|" << obj.position[2] << "|"
             << obj.rotation[0] << "|" << obj.rotation[1] << "|" << obj.rotation[2] << "|"
             << obj.scale[0] << "|" << obj.scale[1] << "|" << obj.scale[2] << "|"
             << obj.color[0] << "|" << obj.color[1] << "|" << obj.color[2] << "|" << obj.color[3] << "|"
             << (obj.hasTexture ? 1 : 0) << "|"
             << (obj.visible ? 1 : 0) << "|"
             << obj.texturePath << "\n";
    }

    file.close();
    currentScenePath = path;
    statusMessage = "Sahne kaydedildi: " + path;
    return true;
}

bool EditorContext::LoadSceneFromFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        statusMessage = "Sahne acilamadi: " + path;
        return false;
    }

    std::string header;
    std::getline(file, header);
    if (header != kSceneHeader) {
        statusMessage = "Gecersiz sahne dosyasi: " + path;
        return false;
    }

    PushUndoSnapshot();

    std::string countLine;
    std::getline(file, countLine);
    int count = 0;
    try {
        count = std::stoi(countLine);
    } catch (...) {
        count = 0;
    }

    std::vector<SceneObject> loadedObjects;
    int maxId = 0;

    for (int i = 0; i < count; i++) {
        std::string line;
        if (!std::getline(file, line)) {
            break;
        }

        std::vector<std::string> fields;
        std::stringstream stream(line);
        std::string field;
        while (std::getline(stream, field, '|')) {
            fields.push_back(field);
        }

        if (fields.size() < 19) {
            continue;
        }

        SceneObject obj;
        obj.id = std::stoi(fields[0]);
        obj.type = PrimitiveTypeFromInt(std::stoi(fields[1]));
        obj.name = fields[2];
        obj.position[0] = std::stof(fields[3]);
        obj.position[1] = std::stof(fields[4]);
        obj.position[2] = std::stof(fields[5]);
        obj.rotation[0] = std::stof(fields[6]);
        obj.rotation[1] = std::stof(fields[7]);
        obj.rotation[2] = std::stof(fields[8]);
        obj.scale[0] = std::stof(fields[9]);
        obj.scale[1] = std::stof(fields[10]);
        obj.scale[2] = std::stof(fields[11]);
        obj.color[0] = std::stof(fields[12]);
        obj.color[1] = std::stof(fields[13]);
        obj.color[2] = std::stof(fields[14]);
        obj.color[3] = std::stof(fields[15]);
        obj.hasTexture = std::stoi(fields[16]) != 0;
        obj.visible = std::stoi(fields[17]) != 0;
        obj.texturePath = fields[18];

        maxId = std::max(maxId, obj.id);
        loadedObjects.push_back(obj);
    }

    m_SceneObjects = loadedObjects;
    m_NextObjectId = maxId + 1;
    m_SelectedObjectId = -1;
    currentScenePath = path;
    statusMessage = "Sahne yuklendi: " + path;
    return true;
}

SceneSnapshot EditorContext::CaptureSnapshot() const {
    SceneSnapshot snapshot;
    snapshot.objects = m_SceneObjects;
    snapshot.selectedId = m_SelectedObjectId;
    snapshot.nextObjectId = m_NextObjectId;
    return snapshot;
}

void EditorContext::ApplySnapshot(const SceneSnapshot& snapshot) {
    m_SceneObjects = snapshot.objects;
    m_SelectedObjectId = snapshot.selectedId;
    m_NextObjectId = snapshot.nextObjectId;
}

void EditorContext::PushUndoSnapshot() {
    m_UndoStack.push_back(CaptureSnapshot());
    if (m_UndoStack.size() > kMaxUndoLevels) {
        m_UndoStack.erase(m_UndoStack.begin());
    }
    m_RedoStack.clear();
}

void EditorContext::Undo() {
    if (m_UndoStack.empty()) {
        return;
    }

    m_RedoStack.push_back(CaptureSnapshot());
    SceneSnapshot snapshot = m_UndoStack.back();
    m_UndoStack.pop_back();
    ApplySnapshot(snapshot);
    statusMessage = "Geri alindi";
}

void EditorContext::Redo() {
    if (m_RedoStack.empty()) {
        return;
    }

    m_UndoStack.push_back(CaptureSnapshot());
    SceneSnapshot snapshot = m_RedoStack.back();
    m_RedoStack.pop_back();
    ApplySnapshot(snapshot);
    statusMessage = "Yineleme uygulandi";
}

bool EditorContext::CanUndo() const {
    return !m_UndoStack.empty();
}

bool EditorContext::CanRedo() const {
    return !m_RedoStack.empty();
}

}
