#include "renderer.h"
#include "camera.h"

#include <glm/gtc/matrix_transform.hpp>
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>

Renderer::Renderer() = default;

Renderer::~Renderer()
{
    if (m_ebo) glDeleteBuffers(1, &m_ebo);
    if (m_vbo) glDeleteBuffers(1, &m_vbo);
    if (m_vao) glDeleteVertexArrays(1, &m_vao);
    if (m_shaderProgram) glDeleteProgram(m_shaderProgram);
}

std::string Renderer::loadFile(const std::string &path)
{
    std::ifstream file(path);
    if (!file.is_open())
    {
        std::cerr << "Failed to open shader file: " << path << std::endl;
        return "";
    }
    std::stringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

GLuint Renderer::compileShader(GLenum type, const std::string &src)
{
    GLuint shader = glCreateShader(type);
    const char *csrc = src.c_str();
    glShaderSource(shader, 1, &csrc, nullptr);
    glCompileShader(shader);

    GLint ok = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok)
    {
        GLint len = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &len);
        std::string log(len, '\0');
        glGetShaderInfoLog(shader, len, nullptr, log.data());
        std::cerr << "Shader compile error: " << log << std::endl;
    }
    return shader;
}

void Renderer::initialize()
{
    initGLState();
    initGeometry();
    initShaders();
}

void Renderer::initGLState()
{
    glEnable(GL_DEPTH_TEST);
}

void Renderer::initGeometry()
{
    const int grid = 10;

    std::vector<float> vertices;
    std::vector<unsigned int> indices;

    auto addFace = [&](glm::vec3 origin, glm::vec3 dx, glm::vec3 dy, glm::vec3 normal)
    {
        int baseIndex = static_cast<int>(vertices.size() / 8);
        
        for (int iy = 0; iy <= grid; ++iy)
        {
            float ty = static_cast<float>(iy) / grid;
            for (int ix = 0; ix <= grid; ++ix)
            {
                float tx = static_cast<float>(ix) / grid;
                
                glm::vec3 pos = origin + dx * (tx - 0.5f) * 1.0f + dy * (ty - 0.5f) * 1.0f;
                vertices.push_back(pos.x);
                vertices.push_back(pos.y);
                vertices.push_back(pos.z);
                vertices.push_back(normal.x);
                vertices.push_back(normal.y);
                vertices.push_back(normal.z);
                vertices.push_back(tx);
                vertices.push_back(ty);
            }
        }

        for (int iy = 0; iy < grid; ++iy)
        {
            for (int ix = 0; ix < grid; ++ix)
            {
                int i0 = baseIndex + iy * (grid + 1) + ix;
                int i1 = i0 + 1;
                int i2 = i0 + (grid + 1);
                int i3 = i2 + 1;

                indices.push_back(i0);
                indices.push_back(i1);
                indices.push_back(i3);

                indices.push_back(i0);
                indices.push_back(i3);
                indices.push_back(i2);
            }
        }
    };
    
    addFace(glm::vec3(0, 0,  0.5f), glm::vec3(1, 0, 0), glm::vec3(0, 1, 0), glm::vec3(0, 0, 1));  // front
    addFace(glm::vec3(0, 0, -0.5f), glm::vec3(-1,0, 0), glm::vec3(0, 1, 0), glm::vec3(0, 0,-1));  // back
    addFace(glm::vec3(-0.5f,0,0),   glm::vec3(0,0, 1), glm::vec3(0, 1, 0), glm::vec3(-1,0, 0));  // left
    addFace(glm::vec3( 0.5f,0,0),   glm::vec3(0,0,-1), glm::vec3(0, 1, 0), glm::vec3( 1,0, 0));  // right
    addFace(glm::vec3(0,-0.5f,0),   glm::vec3(1,0, 0), glm::vec3(0, 0, 1), glm::vec3(0,-1,0));  // bottom
    addFace(glm::vec3(0, 0.5f,0),   glm::vec3(1,0, 0), glm::vec3(0, 0,-1), glm::vec3(0, 1,0));  // top

    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);
    glGenBuffers(1, &m_ebo);

    glBindVertexArray(m_vao);

    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER,
                 vertices.size() * sizeof(float),
                 vertices.data(),
                 GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                 indices.size() * sizeof(unsigned int),
                 indices.data(),
                 GL_STATIC_DRAW);

    GLsizei stride = sizeof(float) * 8;
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);

    m_indexCount = static_cast<GLsizei>(indices.size());
}

void Renderer::initShaders()
{
    std::string vertSrc = loadFile("../shaders/morphing.vert");
    std::string fragSrc = loadFile("../shaders/phong.frag");

    GLuint vs = compileShader(GL_VERTEX_SHADER,   vertSrc);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, fragSrc);

    m_shaderProgram = glCreateProgram();
    glAttachShader(m_shaderProgram, vs);
    glAttachShader(m_shaderProgram, fs);
    glLinkProgram(m_shaderProgram);

    GLint ok = 0;
    glGetProgramiv(m_shaderProgram, GL_LINK_STATUS, &ok);
    if (!ok)
    {
        GLint len = 0;
        glGetProgramiv(m_shaderProgram, GL_INFO_LOG_LENGTH, &len);
        std::string log(len, '\0');
        glGetProgramInfoLog(m_shaderProgram, len, nullptr, log.data());
        std::cerr << "Program link error: " << log << std::endl;
    }

    glDeleteShader(vs);
    glDeleteShader(fs);
}

void Renderer::render(Camera *camera, int width, int height)
{
    if (!camera) return;

    int w = (width  > 0) ? width  : 1;
    int h = (height > 0) ? height : 1;

    glViewport(0, 0, w, h);
    glClearColor(0.05f, 0.05f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::mat4 model = glm::mat4(1.0f);
    glm::mat4 view  = camera->getViewMatrix();
    glm::mat4 proj  = camera->getProjectionMatrix(static_cast<float>(w) / h);

    glUseProgram(m_shaderProgram);

    glUniformMatrix4fv(glGetUniformLocation(m_shaderProgram, "model"), 1, GL_FALSE, &model[0][0]);
    glUniformMatrix4fv(glGetUniformLocation(m_shaderProgram, "view"),  1, GL_FALSE, &view[0][0]);
    glUniformMatrix4fv(glGetUniformLocation(m_shaderProgram, "projection"), 1, GL_FALSE, &proj[0][0]);

    glUniform1f(glGetUniformLocation(m_shaderProgram, "morphFactor"), m_morph);

    glm::vec3 viewPos(0.0f, 0.0f, 5.0f);
    glUniform3fv(glGetUniformLocation(m_shaderProgram, "viewPos"), 1, &viewPos[0]);

    glUniform3f(glGetUniformLocation(m_shaderProgram, "directionalDir"), -0.2f, -1.0f, -0.3f);
    glUniform3f(glGetUniformLocation(m_shaderProgram, "directionalAmbient"), 0.2f, 0.2f, 0.2f);
    glUniform3f(glGetUniformLocation(m_shaderProgram, "directionalDiffuse"), 0.5f, 0.5f, 0.5f);
    glUniform3f(glGetUniformLocation(m_shaderProgram, "directionalSpecular"), 1.0f, 1.0f, 1.0f);
    glUniform1f(glGetUniformLocation(m_shaderProgram, "directionalIntensity"), m_dirIntensity);

    glUniform3f(glGetUniformLocation(m_shaderProgram, "spotPos"), 0.0f, 0.0f, 5.0f);
    glUniform3f(glGetUniformLocation(m_shaderProgram, "spotDir"), 0.0f, 0.0f, -1.0f);
    glUniform3f(glGetUniformLocation(m_shaderProgram, "spotAmbient"), 0.0f, 0.0f, 0.0f);
    glUniform3f(glGetUniformLocation(m_shaderProgram, "spotDiffuse"), 0.8f, 0.8f, 0.9f);
    glUniform3f(glGetUniformLocation(m_shaderProgram, "spotSpecular"), 1.0f, 1.0f, 1.0f);
    glUniform1f(glGetUniformLocation(m_shaderProgram, "spotCutOff"),
                glm::cos(glm::radians(12.5f)));
    glUniform1f(glGetUniformLocation(m_shaderProgram, "spotOuterCutOff"),
                glm::cos(glm::radians(17.5f)));
    glUniform1f(glGetUniformLocation(m_shaderProgram, "spotConstant"), 1.0f);
    glUniform1f(glGetUniformLocation(m_shaderProgram, "spotLinear"),   0.09f);
    glUniform1f(glGetUniformLocation(m_shaderProgram, "spotQuadratic"),0.032f);
    glUniform1f(glGetUniformLocation(m_shaderProgram, "spotIntensity"), m_spotIntensity);

    glUniform1f(glGetUniformLocation(m_shaderProgram, "ambientIntensity"), 1.0f);

    glBindVertexArray(m_vao);
    glDrawElements(GL_TRIANGLES, m_indexCount, GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);
}

void Renderer::resize(int width, int height)
{
    int w = (width  > 0) ? width  : 1;
    int h = (height > 0) ? height : 1;
    glViewport(0, 0, w, h);
}

void Renderer::setMorph(float value)
{
    m_morph = value;
}

void Renderer::setDirectionalIntensity(float value)
{
    m_dirIntensity = value;
}

void Renderer::setSpotIntensity(float value)
{
    m_spotIntensity = value;
}
