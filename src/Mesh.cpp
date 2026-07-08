#include "Mesh.h"

#include <glad/gl.h>

#include <cmath>

namespace GameEditor {

Mesh::Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices) {
    m_IndexCount = static_cast<unsigned int>(indices.size());

    glGenVertexArrays(1, &m_VertexArrayId);
    glGenBuffers(1, &m_VertexBufferId);
    glGenBuffers(1, &m_IndexBufferId);

    glBindVertexArray(m_VertexArrayId);

    glBindBuffer(GL_ARRAY_BUFFER, m_VertexBufferId);
    glBufferData(GL_ARRAY_BUFFER, static_cast<long>(vertices.size() * sizeof(Vertex)), vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_IndexBufferId);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, static_cast<long>(indices.size() * sizeof(unsigned int)), indices.data(), GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, position)));

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, normal)));

    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, uv)));

    glBindVertexArray(0);
}

Mesh::~Mesh() {
    glDeleteBuffers(1, &m_IndexBufferId);
    glDeleteBuffers(1, &m_VertexBufferId);
    glDeleteVertexArrays(1, &m_VertexArrayId);
}

void Mesh::Draw() const {
    glBindVertexArray(m_VertexArrayId);
    glDrawElements(GL_TRIANGLES, static_cast<int>(m_IndexCount), GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);
}

Mesh* Mesh::CreateCube() {
    std::vector<Vertex> vertices = {
        {{-0.5f, -0.5f,  0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        {{ 0.5f, -0.5f,  0.5f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
        {{ 0.5f,  0.5f,  0.5f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{-0.5f,  0.5f,  0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},

        {{ 0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f}},
        {{-0.5f, -0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f}},
        {{-0.5f,  0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {1.0f, 1.0f}},
        {{ 0.5f,  0.5f, -0.5f}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f}},

        {{-0.5f, -0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{-0.5f, -0.5f,  0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},
        {{-0.5f,  0.5f,  0.5f}, {-1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},
        {{-0.5f,  0.5f, -0.5f}, {-1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},

        {{ 0.5f, -0.5f,  0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{ 0.5f, -0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},
        {{ 0.5f,  0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},
        {{ 0.5f,  0.5f,  0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},

        {{-0.5f,  0.5f,  0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}},
        {{ 0.5f,  0.5f,  0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}},
        {{ 0.5f,  0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f}},
        {{-0.5f,  0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f}},

        {{-0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 0.0f}},
        {{ 0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 0.0f}},
        {{ 0.5f, -0.5f,  0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 1.0f}},
        {{-0.5f, -0.5f,  0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 1.0f}},
    };

    std::vector<unsigned int> indices;
    for (unsigned int face = 0; face < 6; face++) {
        unsigned int base = face * 4;
        indices.push_back(base + 0);
        indices.push_back(base + 1);
        indices.push_back(base + 2);
        indices.push_back(base + 2);
        indices.push_back(base + 3);
        indices.push_back(base + 0);
    }

    return new Mesh(vertices, indices);
}

Mesh* Mesh::CreateSphere(int stacks, int slices) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    const float radius = 0.5f;
    const float pi = 3.14159265358979323846f;

    for (int stack = 0; stack <= stacks; stack++) {
        float phi = pi * static_cast<float>(stack) / static_cast<float>(stacks);
        float y = radius * std::cos(phi);
        float ringRadius = radius * std::sin(phi);

        for (int slice = 0; slice <= slices; slice++) {
            float theta = 2.0f * pi * static_cast<float>(slice) / static_cast<float>(slices);
            float x = ringRadius * std::cos(theta);
            float z = ringRadius * std::sin(theta);

            Vertex vertex{};
            vertex.position[0] = x;
            vertex.position[1] = y;
            vertex.position[2] = z;

            float length = std::sqrt(x * x + y * y + z * z);
            if (length < 0.0001f) {
                length = 0.0001f;
            }
            vertex.normal[0] = x / length;
            vertex.normal[1] = y / length;
            vertex.normal[2] = z / length;

            vertex.uv[0] = static_cast<float>(slice) / static_cast<float>(slices);
            vertex.uv[1] = static_cast<float>(stack) / static_cast<float>(stacks);

            vertices.push_back(vertex);
        }
    }

    for (int stack = 0; stack < stacks; stack++) {
        for (int slice = 0; slice < slices; slice++) {
            unsigned int first = static_cast<unsigned int>(stack * (slices + 1) + slice);
            unsigned int second = first + static_cast<unsigned int>(slices) + 1;

            indices.push_back(first);
            indices.push_back(second);
            indices.push_back(first + 1);

            indices.push_back(second);
            indices.push_back(second + 1);
            indices.push_back(first + 1);
        }
    }

    return new Mesh(vertices, indices);
}

Mesh* Mesh::CreateCylinder(int segments) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    const float radius = 0.5f;
    const float halfHeight = 0.5f;
    const float pi = 3.14159265358979323846f;

    unsigned int sideStart = 0;
    for (int i = 0; i <= segments; i++) {
        float theta = 2.0f * pi * static_cast<float>(i) / static_cast<float>(segments);
        float x = radius * std::cos(theta);
        float z = radius * std::sin(theta);
        float u = static_cast<float>(i) / static_cast<float>(segments);

        Vertex bottom{};
        bottom.position[0] = x;
        bottom.position[1] = -halfHeight;
        bottom.position[2] = z;
        bottom.normal[0] = x / radius;
        bottom.normal[1] = 0.0f;
        bottom.normal[2] = z / radius;
        bottom.uv[0] = u;
        bottom.uv[1] = 0.0f;
        vertices.push_back(bottom);

        Vertex top{};
        top.position[0] = x;
        top.position[1] = halfHeight;
        top.position[2] = z;
        top.normal[0] = x / radius;
        top.normal[1] = 0.0f;
        top.normal[2] = z / radius;
        top.uv[0] = u;
        top.uv[1] = 1.0f;
        vertices.push_back(top);
    }

    for (int i = 0; i < segments; i++) {
        unsigned int bottomLeft = sideStart + static_cast<unsigned int>(i) * 2;
        unsigned int topLeft = bottomLeft + 1;
        unsigned int bottomRight = bottomLeft + 2;
        unsigned int topRight = bottomLeft + 3;

        indices.push_back(bottomLeft);
        indices.push_back(bottomRight);
        indices.push_back(topRight);

        indices.push_back(topRight);
        indices.push_back(topLeft);
        indices.push_back(bottomLeft);
    }

    unsigned int bottomCapCenterIndex = static_cast<unsigned int>(vertices.size());
    Vertex bottomCenter{};
    bottomCenter.position[0] = 0.0f;
    bottomCenter.position[1] = -halfHeight;
    bottomCenter.position[2] = 0.0f;
    bottomCenter.normal[0] = 0.0f;
    bottomCenter.normal[1] = -1.0f;
    bottomCenter.normal[2] = 0.0f;
    bottomCenter.uv[0] = 0.5f;
    bottomCenter.uv[1] = 0.5f;
    vertices.push_back(bottomCenter);

    unsigned int bottomRingStart = static_cast<unsigned int>(vertices.size());
    for (int i = 0; i <= segments; i++) {
        float theta = 2.0f * pi * static_cast<float>(i) / static_cast<float>(segments);
        Vertex v{};
        v.position[0] = radius * std::cos(theta);
        v.position[1] = -halfHeight;
        v.position[2] = radius * std::sin(theta);
        v.normal[0] = 0.0f;
        v.normal[1] = -1.0f;
        v.normal[2] = 0.0f;
        v.uv[0] = 0.5f + 0.5f * std::cos(theta);
        v.uv[1] = 0.5f + 0.5f * std::sin(theta);
        vertices.push_back(v);
    }

    for (int i = 0; i < segments; i++) {
        indices.push_back(bottomCapCenterIndex);
        indices.push_back(bottomRingStart + static_cast<unsigned int>(i) + 1);
        indices.push_back(bottomRingStart + static_cast<unsigned int>(i));
    }

    unsigned int topCapCenterIndex = static_cast<unsigned int>(vertices.size());
    Vertex topCenter{};
    topCenter.position[0] = 0.0f;
    topCenter.position[1] = halfHeight;
    topCenter.position[2] = 0.0f;
    topCenter.normal[0] = 0.0f;
    topCenter.normal[1] = 1.0f;
    topCenter.normal[2] = 0.0f;
    topCenter.uv[0] = 0.5f;
    topCenter.uv[1] = 0.5f;
    vertices.push_back(topCenter);

    unsigned int topRingStart = static_cast<unsigned int>(vertices.size());
    for (int i = 0; i <= segments; i++) {
        float theta = 2.0f * pi * static_cast<float>(i) / static_cast<float>(segments);
        Vertex v{};
        v.position[0] = radius * std::cos(theta);
        v.position[1] = halfHeight;
        v.position[2] = radius * std::sin(theta);
        v.normal[0] = 0.0f;
        v.normal[1] = 1.0f;
        v.normal[2] = 0.0f;
        v.uv[0] = 0.5f + 0.5f * std::cos(theta);
        v.uv[1] = 0.5f + 0.5f * std::sin(theta);
        vertices.push_back(v);
    }

    for (int i = 0; i < segments; i++) {
        indices.push_back(topCapCenterIndex);
        indices.push_back(topRingStart + static_cast<unsigned int>(i));
        indices.push_back(topRingStart + static_cast<unsigned int>(i) + 1);
    }

    return new Mesh(vertices, indices);
}

}
