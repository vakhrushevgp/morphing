#pragma once

#include <QMainWindow>

class OpenGLWindow;
class QWidget;
class QSlider;
class QLabel;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    OpenGLWindow *m_glWindow = nullptr;
    QWidget      *m_central  = nullptr;

    QSlider *m_morphSlider      = nullptr;
    QSlider *m_dirLightSlider   = nullptr;
    QSlider *m_spotLightSlider  = nullptr;

    QLabel  *m_morphLabel       = nullptr;
    QLabel  *m_dirLightLabel    = nullptr;
    QLabel  *m_spotLightLabel   = nullptr;

    void setupUi();
    void connectSignals();
};
