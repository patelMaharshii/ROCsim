/**
 * @file particlekernel.h
 * @brief Header file for particle data structures and GPU kernel interface.
 * 
 * Defines the Particle struct, spatial grid cell, and the ParticleKernel
 * class for GPU-accelerated particle physics using AMD HIP.
 * 
 * @author ROCsim Team
 * @date 2025
 */

#ifndef PARTICLEKERNEL_H
#define PARTICLEKERNEL_H

#ifdef HIP_ENABLED
#include <hip/hip_runtime.h>
#endif
#include <vector>

/**
 * @struct Particle
 * @brief Represents a single particle in the simulation.
 * 
 * Contains position, velocity, visual properties, and physical
 * properties for collision detection and physics calculations.
 */
struct Particle
{
    float x, y;    ///< Position in normalized coordinates (-1 to 1)
    float vx, vy;  ///< Velocity components
    float r, g, b; ///< RGB color values (0.0 to 1.0)
    float radius;  ///< Collision radius
    float mass;    ///< Particle mass for physics calculations
};

/**
 * @struct GridCell
 * @brief Cell in the spatial partitioning grid for collision detection.
 * 
 * Contains indices of particles that fall within this cell's bounds.
 */
struct GridCell
{
    std::vector<int> particleIndices; ///< Indices of particles in this cell
};

/**
 * @class ParticleKernel
 * @brief GPU kernel wrapper for HIP-accelerated particle physics.
 * 
 * Manages GPU memory allocation and kernel execution for particle
 * position updates. Falls back to CPU when HIP is not available.
 */
class ParticleKernel
{
public:
    ParticleKernel();
    ~ParticleKernel();

    bool updateParticlesGPU(Particle *particles, int count, float boundary, float damping, bool downwardsGravity);
    bool isHIPAvailable() const;

private:
#ifdef HIP_ENABLED
    Particle *d_particles;       // Device memory pointer
    Particle *h_pinnedParticles; // Pinned host memory for faster transfers
    int allocatedCount;
    bool hipInitialized;

    hipStream_t stream; // For async operations

    void allocateDeviceMemory(int count);
    void freeDeviceMemory();
#endif
};

#endif // PARTICLEKERNEL_H