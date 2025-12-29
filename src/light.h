#ifndef LIGHT_H
#define LIGHT_H

#include <glm/glm.hpp>

struct DirectionalLight {
    glm::vec3 direction;
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
    float intensity = 1.0f;

    DirectionalLight() 
        : direction(-0.2f, -1.0f, -0.3f),
          ambient(0.2f),
          diffuse(0.8f),
          specular(1.0f) {}
};

struct SpotLight {
    glm::vec3 position;
    glm::vec3 direction;
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
    float cutOff;
    float outerCutOff;
    float constant;
    float linear;
    float quadratic;
    float intensity = 1.0f;

    SpotLight()
        : position(1.0f, 2.0f, 1.0f),
          direction(-1.0f, -1.0f, -1.0f),
          ambient(0.0f),
          diffuse(1.0f),
          specular(1.0f),
          cutOff(glm::cos(glm::radians(12.5f))),
          outerCutOff(glm::cos(glm::radians(15.0f))),
          constant(1.0f),
          linear(0.09f),
          quadratic(0.032f) {}
};

#endif // LIGHT_H