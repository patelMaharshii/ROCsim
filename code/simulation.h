/**
 * @file simulation.h
 * @brief Abstract base class interface for simulations.
 * 
 * Defines the common interface that all simulation types must implement
 * for serialization and lifecycle management.
 * 
 * @author ROCsim Team
 * @date 2025
 */

#pragma once

#include <QJsonObject>
#include <QString>

/**
 * @class Simulation
 * @brief Abstract base class for simulation implementations.
 * 
 * Defines the interface for serialization (toJson/fromJson) and
 * state management (reset) that all simulation types must implement.
 */
class Simulation {
public:
    virtual ~Simulation() = default;

    /** @return String identifier for the simulation type. */
    virtual QString type() const = 0;

    /** @return Serialized simulation state as JSON. */
    virtual QJsonObject toJson() const = 0;
    
    /** @brief Load simulation state from JSON. */
    virtual void fromJson(const QJsonObject& obj) = 0;

    /** @brief Reset simulation to initial state. */
    virtual void reset() = 0;
};
