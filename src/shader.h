#ifndef SHADER_H
#define SHADER_H

#include <string>
#include <glm/glm.hpp>
#include <GL/glew.h>

class Shader {
public:
    Shader() = default;
    ~Shader();

    bool loadFromFile(const std::string &vertexPath, const std::string &fragmentPath);
    bool loadFromString(const std::string &vertexSource, const std::string &fragmentSource);

    void use() const;
    void unuse() const;

    void setUniform1i(const std::string &name, int value) const;
    void setUniform1f(const std::string &name, float value) const;
    void setUniform2f(const std::string &name, float x, float y) const;
    void setUniform3f(const std::string &name, float x, float y, float z) const;
    void setUniform3f(const std::string &name, const glm::vec3 &value) const;
    void setUniform4f(const std::string &name, float x, float y, float z, float w) const;
    void setUniformMatrix4fv(const std::string &name, const glm::mat4 &mat) const;

    GLuint getProgram() const { return m_program; }
    bool isValid() const { return m_program != 0; }

private:
    GLuint compileShader(GLenum type, const std::string &source);
    GLuint linkProgram(GLuint vertex, GLuint fragment);
    GLint getUniformLocation(const std::string &name) const;
    
    GLuint m_program = 0;
    mutable std::unordered_map<std::string, GLint> m_uniformCache;
};

#endif // SHADER_H