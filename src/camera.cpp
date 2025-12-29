#include "camera.h"

Camera::Camera()
    : m_position(0.0f, 0.0f, 5.0f)
    , m_front(0.0f, 0.0f, -1.0f)
    , m_worldUp(0.0f, 1.0f, 0.0f)
    , m_yaw(-90.0f)
    , m_pitch(0.0f)
    , m_fov(45.0f)
    , m_moveSpeed(0.1f)
    , m_mouseSensitivity(0.1f)
{
    updateCameraVectors();
}

glm::mat4 Camera::getViewMatrix() const
{
    return glm::lookAt(m_position, m_position + m_front, m_up);
}

glm::mat4 Camera::getProjectionMatrix(float aspect) const
{
    return glm::perspective(glm::radians(m_fov), aspect, 0.1f, 100.0f);
}

void Camera::moveForward()
{
    m_position += m_front * m_moveSpeed;
}

void Camera::moveBackward()
{
    m_position -= m_front * m_moveSpeed;
}

void Camera::moveLeft()
{
    m_position -= m_right * m_moveSpeed;
}

void Camera::moveRight()
{
    m_position += m_right * m_moveSpeed;
}

void Camera::moveUp()
{
    m_position += m_worldUp * m_moveSpeed;
}

void Camera::moveDown()
{
    m_position -= m_worldUp * m_moveSpeed;
}

void Camera::rotate(float deltaX, float deltaY)
{
    m_yaw   += deltaX * m_mouseSensitivity;
    m_pitch += deltaY * m_mouseSensitivity;

    if (m_pitch > 89.0f)  m_pitch = 89.0f;
    if (m_pitch < -89.0f) m_pitch = -89.0f;

    updateCameraVectors();
}

void Camera::zoom(float delta)
{
    m_fov -= delta * 0.05f;
    if (m_fov < 1.0f)  m_fov = 1.0f;
    if (m_fov > 90.0f) m_fov = 90.0f;
}

void Camera::updateCameraVectors()
{
    glm::vec3 front;
    front.x = cos(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
    front.y = sin(glm::radians(m_pitch));
    front.z = sin(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
    m_front = glm::normalize(front);

    m_right = glm::normalize(glm::cross(m_front, m_worldUp));
    m_up    = glm::normalize(glm::cross(m_right, m_front));
}
