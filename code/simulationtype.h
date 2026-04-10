/**
 * @file simulationtype.h
 * @brief Defines simulation type enumeration and conversion utilities.
 * 
 * Provides the SimulationType enum and helper functions for converting
 * between enum values and string representations for serialization.
 * 
 * @author ROCsim Team
 * @date 2025
 */

#pragma once
#include <QString>

/**
 * @enum SimulationType
 * @brief Types of physics simulations supported by ROCsim.
 */
enum class SimulationType {
    Particles,  ///< N-body particle simulation with collisions
    Springs     ///< Spring-mass harmonic oscillator simulation
};

/**
 * @brief Convert a string to SimulationType.
 * @param s String representation ("particles" or "springs")
 * @return Corresponding SimulationType, defaults to Particles
 */
inline SimulationType simulationTypeFromString(const QString& s) {
    if (s == "particles") return SimulationType::Particles;
    if (s == "springs")   return SimulationType::Springs;
    return SimulationType::Particles; // default
}

/**
 * @brief Convert SimulationType to string.
 * @param t SimulationType enum value
 * @return String representation for serialization
 */
inline QString simulationTypeToString(SimulationType t) {
    switch (t) {
    case SimulationType::Particles: return "particles";
    case SimulationType::Springs:   return "springs";
    }
    return "particles";
}
