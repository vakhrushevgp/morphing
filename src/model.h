#ifndef MODEL_H
#define MODEL_H

#include <vector>
#include <glm/glm.hpp>
#include <GL/glew.h>

struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 texCoord;
};

class Model {
public:
    Model() = default;
    ~Model();

    bool loadFromGLTF(const std::string &path);
    void render() const;

    const std::vector<Vertex> &getVertices() const { return m_vertices; }
    const std::vector<unsigned int> &getIndices() const { return m_indices; }
    
    GLuint getVAO() const { return m_vao; }
    size_t getIndexCount() const { return m_indices.size(); }

private:
    void setupMesh();
    void createTestCube();

    std::vector<Vertex> m_vertices;
    std::vector<unsigned int> m_indices;

    GLuint m_vao = 0;
    GLuint m_vbo = 0;
    GLuint m_ebo = 0;
};

#endif // MODEL_H