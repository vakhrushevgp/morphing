#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <string>

class Camera;

class Renderer
{
public:
    Renderer();
    ~Renderer();

    void initialize();
    void render(Camera *camera, int width, int height);
    void resize(int width, int height);

    void setMorph(float value);
    void setDirectionalIntensity(float value);
    void setSpotIntensity(float value);

private:
    GLuint m_vao = 0;
    GLuint m_vbo = 0;
    GLuint m_ebo = 0;
    
    GLsizei m_indexCount = 0;

    GLuint m_shaderProgram = 0;

    float m_morph  = 0.0f;
    float m_dirIntensity  = 1.0f;
    float m_spotIntensity = 1.0f;

    void initGLState();
    void initGeometry();
    void initShaders();
    
    std::string loadFile(const std::string &path);
    GLuint compileShader(GLenum type, const std::string &src);
};
