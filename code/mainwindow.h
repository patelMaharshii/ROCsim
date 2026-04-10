/**
 * @file mainwindow.h
 * @brief Header file for the MainWindow class.
 * 
 * Defines the main application window that contains the simulation
 * view, control panels, and menu system for the ROCsim application.
 * 
 * @author ROCsim Team
 * @date 2025
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QFrame>
#include <QList>
#include <QProcess>
#include <QTimer>
#include <QSpinBox>
#include <QSlider>
#include <QLabel>
#include "simulationfacade.h"
#include "springmassglwidget.h"

// Forward declarations
class TopToolbar;
class OpenGLWidget;

QT_BEGIN_NAMESPACE
namespace Ui
{
    class MainWindow;
}
QT_END_NAMESPACE

/**
 * @class AccordionSection
 * @brief Collapsible UI section for the right sidebar.
 * 
 * Implements accordion-style expanding/collapsing behavior for
 * organizing controls in the sidebar. Clicking the header button
 * toggles visibility of the content frame.
 */
class AccordionSection : public QObject
{
    Q_OBJECT
public:
    /**
     * @brief Construct an accordion section.
     * @param headerButton Button that triggers expand/collapse
     * @param contentFrame Frame containing the section content
     * @param parent Parent QObject for memory management
     */
    AccordionSection(QPushButton *headerButton, QFrame *contentFrame, QObject *parent = nullptr)
        : QObject(parent), m_headerButton(headerButton), m_contentFrame(contentFrame)
    {
        m_contentFrame->setVisible(false);
        connect(m_headerButton, &QPushButton::clicked, this, &AccordionSection::toggle);
    }

private slots:
    /** @brief Toggle visibility of the content frame. */
    void toggle()
    {
        m_contentFrame->setVisible(!m_contentFrame->isVisible());
    }

private:
    QPushButton *m_headerButton;  ///< Header button that triggers toggle
    QFrame *m_contentFrame;       ///< Content frame to show/hide
};

/**
 * @class MainWindow
 * @brief Main application window for the ROCsim simulator.
 * 
 * Contains the OpenGL simulation view, control panels for adjusting
 * simulation parameters, and menu system for file operations.
 * Manages the lifecycle of simulations and coordinates between
 * UI components and the simulation engine.
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void loadSimulation(const QString &filePath);
    void setSimulationType(SimulationType type);

private slots:
    void on_EnableDowardsGravity_clicked(bool checked);
    void on_enableHIP_clicked(bool checked);
    void on_horizontalSlider_valueChanged(int value);
    void onStatsChanged(float fps, int objects);
    void on_terminateButton_pressed();
    void on_particleCountBox_valueChanged(int arg1);

    // Spring control slots
    void onSpringMassChanged(int value);
    void onGravityChanged(int value);
    void onStiffnessChanged(int value);
    void onResetSpringClicked();

private:
    void setupUI();
    void testHIP();
    qint64 getProcessMemoryUsage();
    void updateMemoryStats();
    void createSpringControls();
    void showSpringControls(bool show);

    Ui::MainWindow *ui;
    TopToolbar *topToolbar;
    OpenGLWidget *openGLWidget;

    QProcess *processInfo;
    QTimer *memoryTimer;

    QList<AccordionSection *> sections;
    SimulationFacade *simulation = nullptr;

    // Spring control widgets
    QLabel *springMassLabel = nullptr;
    QSpinBox *springMassSpinBox = nullptr;
    QLabel *gravityLabel = nullptr;
    QSlider *gravitySlider = nullptr;
    QLabel *gravityValueLabel = nullptr;
    QLabel *stiffnessLabel = nullptr;
    QSlider *stiffnessSlider = nullptr;
    QLabel *stiffnessValueLabel = nullptr;
    QPushButton *resetSpringButton = nullptr;

    // Store current values for display
    float lastFps = 0.0f;
    int lastObjects = 0;
    qint64 lastMemUsageKB = 0;
};

#endif // MAINWINDOW_H
