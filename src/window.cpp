#include "window.h"
#include "renderer.h"
#include "camera.h"

#include <QKeyEvent>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QSurfaceFormat>
#include <iostream>

OpenGLWindow::OpenGLWindow(QWindow *parent)
    : QOpenGLWindow(NoPartialUpdate, parent)
{
    QSurfaceFormat fmt;
    fmt.setDepthBufferSize(24);
    fmt.setStencilBufferSize(8);
    fmt.setVersion(3, 3);
    fmt.setProfile(QSurfaceFormat::CoreProfile);
    setFormat(fmt);

    std::cout << "OpenGLWindow: created" << std::endl;
}

OpenGLWindow::~OpenGLWindow() = default;

void OpenGLWindow::initializeGL()
{
    std::cout << "OpenGLWindow::initializeGL()" << std::endl;
    GLenum err = glewInit();
    if (err != GLEW_OK)
    {
        std::cerr << "GLEW init error: "
                  << reinterpret_cast<const char*>(glewGetErrorString(err))
                  << std::endl;
    }
    else
    {
        std::cout << "GLEW initialized, version: "
                  << reinterpret_cast<const char*>(glewGetString(GLEW_VERSION))
                  << std::endl;
    }

    m_camera   = std::make_unique<Camera>();
    m_renderer = std::make_unique<Renderer>();

    m_renderer->initialize();
}

void OpenGLWindow::paintGL()
{
    if (m_renderer && m_camera)
        m_renderer->render(m_camera.get(), width(), height());
}

void OpenGLWindow::resizeGL(int w, int h)
{
    QOpenGLWindow::resizeGL(w, h);
}

void OpenGLWindow::keyPressEvent(QKeyEvent *event)
{
    if (!m_camera)
    {
        QOpenGLWindow::keyPressEvent(event);
        return;
    }

    bool handled = true;

    switch (event->key())
    {
    case Qt::Key_W: m_camera->moveForward();  break;
    case Qt::Key_S: m_camera->moveBackward(); break;
    case Qt::Key_A: m_camera->moveLeft();     break;
    case Qt::Key_D: m_camera->moveRight();    break;
    case Qt::Key_Space:   m_camera->moveUp();   break;
    case Qt::Key_Control: m_camera->moveDown(); break;

    case Qt::Key_M:
        if (m_renderer) m_renderer->setMorph(1.0f);
        break;
    case Qt::Key_N:
        if (m_renderer) m_renderer->setMorph(0.0f);
        break;

    default:
        handled = false;
        break;
    }

    if (handled)
        update();
    else
        QOpenGLWindow::keyPressEvent(event);
}

void OpenGLWindow::mouseMoveEvent(QMouseEvent *event)
{
    if (!m_camera)
    {
        QOpenGLWindow::mouseMoveEvent(event);
        return;
    }

    if (event->buttons() & Qt::RightButton)
    {
        QPoint delta = event->pos() - m_lastMousePos;
        m_lastMousePos = event->pos();

        m_camera->rotate(static_cast<float>(delta.x()),
                         static_cast<float>(-delta.y()));
        update();
    }
    else
    {
        m_lastMousePos = event->pos();
    }
}

void OpenGLWindow::wheelEvent(QWheelEvent *event)
{
    if (!m_camera)
    {
        QOpenGLWindow::wheelEvent(event);
        return;
    }

    m_camera->zoom(static_cast<float>(event->angleDelta().y()));
    update();
}

void OpenGLWindow::setMorph(float value)
{
    if (!m_renderer) return;
    if (value < 0.0f) value = 0.0f;
    if (value > 1.0f) value = 1.0f;
    m_renderer->setMorph(value);
    update();
}

void OpenGLWindow::setDirectionalIntensity(float value)
{
    if (!m_renderer) return;
    if (value < 0.0f) value = 0.0f;
    m_renderer->setDirectionalIntensity(value);
    update();
}

void OpenGLWindow::setSpotIntensity(float value)
{
    if (!m_renderer) return;
    if (value < 0.0f) value = 0.0f;
    m_renderer->setSpotIntensity(value);
    update();
}
