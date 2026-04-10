/**
 * @file simulationfacade.cpp
 * @brief Implementation of the SimulationFacade class.
 * 
 * This file implements the facade pattern to decouple the UI layer
 * from specific simulation implementations. Provides a unified interface
 * for controlling particles and spring simulations.
 * 
 * @author ROCsim Team
 * @date 2025
 */

#include "simulationfacade.h"
#include <QDebug>
#include <stdexcept>

/**
 * @brief Construct a SimulationFacade.
 * @param glWidget Pointer to the OpenGLWidget container
 * 
 * The facade stores a reference to the OpenGL widget to delegate
 * simulation control operations to the appropriate simulation type.
 */
SimulationFacade::SimulationFacade(OpenGLWidget* glWidget)
    : openGLWidget(glWidget)
{
    if (!glWidget) {
        qWarning() << "SimulationFacade initialized with null OpenGLWidget";
    }
}

/**
 * @brief Set the active simulation type.
 * @param type SimulationType to switch to (Particles or Springs)
 * 
 * Updates the internal state and notifies the OpenGLWidget to
 * create the appropriate simulation widget.
 */
void SimulationFacade::setSimulationType(SimulationType type)
{
    currentType = type;
    if (openGLWidget) {
        openGLWidget->setSimulationType(type);
    }
}

/**
 * @brief Toggle grid display for particle simulation.
 * @param enable true to show grid, false to hide
 */
void SimulationFacade::toggleGrid(bool enable) {
    if (currentType != SimulationType::Particles) return;
    if (auto pw = openGLWidget ? openGLWidget->getParticlesWidget() : nullptr)
        pw->toggleGridDisplay(enable);
}

/**
 * @brief Set the mass of all particles.
 * @param mass New mass value to apply to all particles
 */
void SimulationFacade::setParticleMass(float mass) {
    if (currentType != SimulationType::Particles) return;
    if (auto pw = openGLWidget ? openGLWidget->getParticlesWidget() : nullptr)
        pw->setAllParticlesMass(mass);
}

/**
 * @brief Set the simulation update speed.
 * @param speed Speed value from slider (higher = faster)
 */
void SimulationFacade::setSimulationSpeed(int speed) {
    if (currentType != SimulationType::Particles) return;
    if (auto pw = openGLWidget ? openGLWidget->getParticlesWidget() : nullptr)
        pw->setSimulationSpeed(speed);
}

/**
 * @brief Set the velocity damping factor.
 * @param factor Damping factor (0.0 = no damping, 1.0 = full damping)
 */
void SimulationFacade::setDamping(float factor) {
    if (currentType != SimulationType::Particles) return;
    if (auto pw = openGLWidget ? openGLWidget->getParticlesWidget() : nullptr)
        pw->setDamping(factor);
}

/**
 * @brief Enable or disable particle-particle collisions.
 * @param enable true to enable collisions, false to disable
 */
void SimulationFacade::toggleCollisions(bool enable) {
    if (currentType != SimulationType::Particles) return;
    if (auto pw = openGLWidget ? openGLWidget->getParticlesWidget() : nullptr)
        pw->setCollisionsStatus(enable);
}

/**
 * @brief Enable or disable downward gravity.
 * @param enable true to enable gravity, false to disable
 */
void SimulationFacade::setGravity(bool enable) {
    if (currentType != SimulationType::Particles) return;
    if (auto pw = openGLWidget ? openGLWidget->getParticlesWidget() : nullptr)
        pw->setDownwardsGravity(enable);
}

/**
 * @brief Toggle simulation pause state.
 */
void SimulationFacade::togglePause() {
    if (currentType != SimulationType::Particles) return;
    if (auto pw = openGLWidget ? openGLWidget->getParticlesWidget() : nullptr)
        pw->togglePause();
}

/**
 * @brief Save the current simulation state to JSON.
 * @return QJsonObject containing the serialized simulation state
 */
QJsonObject SimulationFacade::save() const
{
    try {
        QJsonObject root;
        root["version"] = 1;

        QJsonObject sim;

        if (currentType == SimulationType::Particles) {
            if (auto pw = openGLWidget ? openGLWidget->getParticlesWidget() : nullptr)
                sim = pw->toJson();
        }
        else if (currentType == SimulationType::Springs) {
            sim["type"] = "springs";
            // Future: Add spring widget serialization
        }

        root["simulation"] = sim;
        return root;
    } catch (const std::exception &e) {
        qWarning() << "Failed to save simulation:" << e.what();
        return QJsonObject();
    }
}

/**
 * @brief Load simulation state from JSON.
 * @param root QJsonObject containing the serialized simulation state
 */
void SimulationFacade::load(const QJsonObject& root)
{
    try {
        QJsonObject simObj = root["simulation"].toObject();
        QString typeStr = simObj["type"].toString();

        if (typeStr == "particles") {
            currentType = SimulationType::Particles;
            if (openGLWidget) {
                openGLWidget->setSimulationType(SimulationType::Particles);

                if (auto pw = openGLWidget->getParticlesWidget())
                    pw->fromJson(simObj);
            }
        }
        else if (typeStr == "springs") {
            currentType = SimulationType::Springs;
            if (openGLWidget) {
                openGLWidget->setSimulationType(SimulationType::Springs);
            }
            // Future: Add spring widget deserialization
        }
        
        qDebug() << "Simulation loaded successfully, type:" << typeStr;
    } catch (const std::exception &e) {
        qWarning() << "Failed to load simulation:" << e.what();
    }
}


