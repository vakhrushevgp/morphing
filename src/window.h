#pragma once

#include <GL/glew.h>
#include <QOpenGLWindow>
#include <QPoint>
#include <memory>

class Renderer;
class Camera;

class OpenGLWindow : public QOpenGLWindow
{
    Q_OBJECT

public:
    explicit OpenGLWindow(QWindow *parent = nullptr);
    ~OpenGLWindow() override;

    void setMorph(float value);
    void setDirectionalIntensity(float value);
    void setSpotIntensity(float value);

protected:
    void initializeGL() override;
    void paintGL() override;
    void resizeGL(int w, int h) override;

    void keyPressEvent(QKeyEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;

private:
    std::unique_ptr<Renderer> m_renderer;
    std::unique_ptr<Camera>   m_camera;
    
    QPoint m_lastMousePos;
};
