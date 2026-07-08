#pragma once

#include <vector>

namespace GameEditor {

struct Vertex {
    float position[3];
    float normal[3];
    float uv[2];
};

class Mesh {
public:
    Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);
    ~Mesh();

    void Draw() const;

    static Mesh* CreateCube();
    static Mesh* CreateSphere(int stacks, int slices);
    static Mesh* CreateCylinder(int segments);

private:
    unsigned int m_VertexArrayId;
    unsigned int m_VertexBufferId;
    unsigned int m_IndexBufferId;
    unsigned int m_IndexCount;
};

}
