#include "mainwindow.h"
#include "window.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSlider>
#include <QLabel>
#include <QWindow>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUi();
    connectSignals();
}

MainWindow::~MainWindow() = default;

void MainWindow::setupUi()
{
    resize(1280, 720);

    m_central = new QWidget(this);
    setCentralWidget(m_central);

    auto *mainLayout = new QVBoxLayout(m_central);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(4);

    m_glWindow = new OpenGLWindow();
    auto *glContainer = QWidget::createWindowContainer(m_glWindow, m_central);
    glContainer->setMinimumSize(640, 480);
    glContainer->setFocusPolicy(Qt::StrongFocus);

    mainLayout->addWidget(glContainer, 1);

    auto *panel = new QWidget(m_central);
    auto *panelLayout = new QHBoxLayout(panel);
    panelLayout->setContentsMargins(8, 4, 8, 4);
    panelLayout->setSpacing(12);

    m_morphLabel = new QLabel("Morph: 0.00", panel);
    m_morphSlider = new QSlider(Qt::Horizontal, panel);
    m_morphSlider->setRange(0, 100);
    m_morphSlider->setValue(0);

    auto *morphLayout = new QVBoxLayout();
    morphLayout->addWidget(m_morphLabel);
    morphLayout->addWidget(m_morphSlider);
    panelLayout->addLayout(morphLayout, 1);

    m_dirLightLabel = new QLabel("Dir light: 1.0", panel);
    m_dirLightSlider = new QSlider(Qt::Horizontal, panel);
    m_dirLightSlider->setRange(0, 200);
    m_dirLightSlider->setValue(100);

    auto *dirLayout = new QVBoxLayout();
    dirLayout->addWidget(m_dirLightLabel);
    dirLayout->addWidget(m_dirLightSlider);
    panelLayout->addLayout(dirLayout, 1);

    m_spotLightLabel = new QLabel("Spot light: 1.0", panel);
    m_spotLightSlider = new QSlider(Qt::Horizontal, panel);
    m_spotLightSlider->setRange(0, 200);
    m_spotLightSlider->setValue(100);

    auto *spotLayout = new QVBoxLayout();
    spotLayout->addWidget(m_spotLightLabel);
    spotLayout->addWidget(m_spotLightSlider);
    panelLayout->addLayout(spotLayout, 1);

    mainLayout->addWidget(panel, 0);
}

void MainWindow::connectSignals()
{
    QObject::connect(m_morphSlider, &QSlider::valueChanged,
                     this, [this](int value)
    {
        float morph = value / 100.0f;
        m_morphLabel->setText(QString("Morph: %1").arg(morph, 0, 'f', 2));
        if (m_glWindow)
            m_glWindow->setMorph(morph);
    });

    QObject::connect(m_dirLightSlider, &QSlider::valueChanged,
                     this, [this](int value)
    {
        float intensity = value / 100.0f * 2.0f;
        m_dirLightLabel->setText(QString("Dir light: %1").arg(intensity, 0, 'f', 2));
        if (m_glWindow)
            m_glWindow->setDirectionalIntensity(intensity);
    });

    QObject::connect(m_spotLightSlider, &QSlider::valueChanged,
                     this, [this](int value)
    {
        float intensity = value / 100.0f * 2.0f;
        m_spotLightLabel->setText(QString("Spot light: %1").arg(intensity, 0, 'f', 2));
        if (m_glWindow)
            m_glWindow->setSpotIntensity(intensity);
    });
}
