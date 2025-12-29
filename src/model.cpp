#include "model.h"
#include <iostream>
#include <fstream>
#include <cstring>


Model::~Model() {
    if (m_vao != 0) glDeleteVertexArrays(1, &m_vao);
    if (m_vbo != 0) glDeleteBuffers(1, &m_vbo);
    if (m_ebo != 0) glDeleteBuffers(1, &m_ebo);
}

bool Model::loadFromGLTF(const std::string &path) {
    createTestCube();
    setupMesh();
    return true;
}

void Model::createTestCube() {
    m_vertices = {
        {{-1, -1,  1}, { 0,  0,  1}, {0, 0}},
        {{ 1, -1,  1}, { 0,  0,  1}, {1, 0}},
        {{ 1,  1,  1}, { 0,  0,  1}, {1, 1}},
        {{-1,  1,  1}, { 0,  0,  1}, {0, 1}},

        {{-1, -1, -1}, { 0,  0, -1}, {1, 0}},
        {{-1,  1, -1}, { 0,  0, -1}, {1, 1}},
        {{ 1,  1, -1}, { 0,  0, -1}, {0, 1}},
        {{ 1, -1, -1}, { 0,  0, -1}, {0, 0}},

        {{-1,  1, -1}, { 0,  1,  0}, {0, 1}},
        {{-1,  1,  1}, { 0,  1,  0}, {0, 0}},
        {{ 1,  1,  1}, { 0,  1,  0}, {1, 0}},
        {{ 1,  1, -1}, { 0,  1,  0}, {1, 1}},

        {{-1, -1, -1}, { 0, -1,  0}, {1, 1}},
        {{ 1, -1, -1}, { 0, -1,  0}, {0, 1}},
        {{ 1, -1,  1}, { 0, -1,  0}, {0, 0}},
        {{-1, -1,  1}, { 0, -1,  0}, {1, 0}},

        {{ 1, -1, -1}, { 1,  0,  0}, {1, 0}},
        {{ 1,  1, -1}, { 1,  0,  0}, {1, 1}},
        {{ 1,  1,  1}, { 1,  0,  0}, {0, 1}},
        {{ 1, -1,  1}, { 1,  0,  0}, {0, 0}},

        {{-1, -1, -1}, {-1,  0,  0}, {0, 0}},
        {{-1, -1,  1}, {-1,  0,  0}, {1, 0}},
        {{-1,  1,  1}, {-1,  0,  0}, {1, 1}},
        {{-1,  1, -1}, {-1,  0,  0}, {0, 1}},
    };

    m_indices = {
        0,  1,  2,  2,  3,  0,
        4,  5,  6,  6,  7,  4,
        8,  9, 10, 10, 11,  8,
        12, 13, 14, 14, 15, 12,
        16, 17, 18, 18, 19, 16,
        20, 21, 22, 22, 23, 20
    };
}

void Model::setupMesh() {
    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);
    glGenBuffers(1, &m_ebo);

    glBindVertexArray(m_vao);

    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, m_vertices.size() * sizeof(Vertex), m_vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, m_indices.size() * sizeof(unsigned int), m_indices.data(), GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));

    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoord));

    glBindVertexArray(0);
}

void Model::render() const {
    if (m_vao == 0) return;
    glBindVertexArray(m_vao);
    glDrawElements(GL_TRIANGLES, m_indices.size(), GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}