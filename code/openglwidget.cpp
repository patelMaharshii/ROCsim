/**
 * @file openglwidget.cpp
 * @brief Implementation of the OpenGLWidget singleton container class.
 * 
 * This file provides a container widget that manages different simulation
 * types (particles, springs) and handles switching between them at runtime.
 * Uses the Singleton pattern to ensure only one instance exists.
 * 
 * @author ROCsim Team
 * @date 2025
 */

#include "openglwidget.h"
#include "particlesglwidget.h"
#include "springmassglwidget.h"

#include <QDebug>
#include <stdexcept>

// Singleton instance pointer
OpenGLWidget *OpenGLWidget::instance = nullptr;

/**
 * @brief Private constructor for singleton pattern.
 * @param parent Parent QWidget
 * 
 * Initializes the container layout and creates the default simulation widget.
 */
OpenGLWidget::OpenGLWidget(QWidget *parent)
    : QWidget(parent)
{
    qDebug() << "OpenGLWidget instance created";

    try {
        layout = new QVBoxLayout(this);
        layout->setContentsMargins(0, 0, 0, 0);

        createSimulationWidget(); // Default simulation type = particles
    } catch (const std::exception &e) {
        qCritical() << "Failed to initialize OpenGLWidget:" << e.what();
    }
}

OpenGLWidget::~OpenGLWidget()
{
    qDebug() << "OpenGLWidget instance destroyed";
}

/**
 * @brief Get the singleton instance of OpenGLWidget.
 * @param parent Parent widget (only used on first call)
 * @return Pointer to the singleton OpenGLWidget instance
 * 
 * Creates the instance on first call, returns existing instance thereafter.
 * Thread-safety note: This implementation is not thread-safe.
 */
OpenGLWidget *OpenGLWidget::getInstance(QWidget *parent)
{
    if (!instance)
    {
        try {
            instance = new OpenGLWidget(parent);
        } catch (const std::exception &e) {
            qCritical() << "Failed to create OpenGLWidget instance:" << e.what();
            return nullptr;
        }
    }
    return instance;
}

/**
 * @brief Switch the active simulation type.
 * @param type The new SimulationType to display
 * 
 * Clears the current simulation widget and creates a new one
 * of the specified type. Does nothing if already on the requested type.
 */
void OpenGLWidget::setSimulationType(SimulationType type)
{
    if (type == currentType)
        return;

    currentType = type;
    clearLayout();
    
    try {
        createSimulationWidget();
    } catch (const std::exception &e) {
        qCritical() << "Failed to create simulation widget:" << e.what();
    }
}

/**
 * @brief Reset the widget to its initial state.
 * 
 * Clears the current simulation and creates a fresh particle simulation.
 * Used when the user wants to restart the simulation from scratch.
 */
void OpenGLWidget::reset()
{
    clearLayout();
    currentType = SimulationType::Particles;
    
    try {
        createSimulationWidget();
    } catch (const std::exception &e) {
        qCritical() << "Failed to reset simulation widget:" << e.what();
    }
}

/**
 * @brief Clean up the current simulation widget.
 * 
 * Safely deletes the current widget and nullifies all widget pointers.
 * Uses deleteLater() to ensure Qt event processing completes safely.
 */
void OpenGLWidget::clearLayout()
{
    if (currentWidget)
    {
        currentWidget->deleteLater();
        currentWidget = nullptr;
    }

    // Reset widget pointers to prevent dangling references
    particlesWidget = nullptr;
    springDemoWidget = nullptr;
}

/**
 * @brief Create a new simulation widget based on current type.
 * 
 * Instantiates the appropriate widget class (ParticlesGLWidget or
 * SpringMassGLWidget) and connects necessary signals.
 * 
 * @throws std::bad_alloc if widget allocation fails
 */
void OpenGLWidget::createSimulationWidget()
{
    try {
        switch (currentType)
        {
        case SimulationType::Particles:
        {
            // Create particle simulation widget with configured count
            particlesWidget = new ParticlesGLWidget(this, this->particle_count);
            currentWidget = particlesWidget;

            // Forward stats updates to parent containers
            connect(particlesWidget, &ParticlesGLWidget::statsUpdated,
                    this, &OpenGLWidget::statsChanged);
            break;
        }

        case SimulationType::Springs: 
        {
            // Create spring-mass simulation widget
            SpringMassGLWidget *springWidget = new SpringMassGLWidget(this);
            springDemoWidget = springWidget;
            currentWidget = springWidget;

            // Note: SpringMassGLWidget doesn't emit statsUpdated currently
            // Future enhancement: add stats signal to spring simulation
            break;
        }
        
        default:
            qWarning() << "Unknown simulation type requested";
            return;
        }

        // Add the new widget to the layout
        if (currentWidget && layout) {
            layout->addWidget(currentWidget);
        }
    } catch (const std::bad_alloc &e) {
        qCritical() << "Memory allocation failed for simulation widget:" << e.what();
        throw; // Re-throw to allow caller to handle
    }
}