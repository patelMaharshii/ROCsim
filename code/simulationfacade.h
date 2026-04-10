/**
 * @file simulationfacade.h
 * @brief Header file for the SimulationFacade class.
 * 
 * Defines the facade pattern implementation that provides a simplified
 * interface for controlling simulations from the UI layer.
 * 
 * @author ROCsim Team
 * @date 2025
 */

#ifndef SIMULATIONFACADE_H
#define SIMULATIONFACADE_H

#pragma once
#include "openglwidget.h"
#include <QJsonObject>

/**
 * @class SimulationFacade
 * @brief Facade pattern for simulation control.
 * 
 * Provides a simplified, unified interface for the UI to interact with
 * different simulation types. Decouples the MainWindow from specific
 * simulation widget implementations.
 */
class SimulationFacade {
public:
    /**
     * @brief Construct a SimulationFacade.
     * @param glWidget Pointer to the OpenGLWidget container
     */
    SimulationFacade(OpenGLWidget* glWidget);

    void setSimulationType(SimulationType type);
    void toggleGrid(bool enable);
    void setParticleMass(float mass);
    void setSimulationSpeed(int speed);
    void setDamping(float factor);
    void toggleCollisions(bool enable);
    void setGravity(bool enable);
    void togglePause();

    QJsonObject save() const;
    void load(const QJsonObject& obj);

private:
    // OpenGLWidget* openGLWidget = OpenGLWidget::getInstance();
    OpenGLWidget* openGLWidget;
    SimulationType currentType = SimulationType::Particles;
};

#endif // SIMULATIONFACADE_H
