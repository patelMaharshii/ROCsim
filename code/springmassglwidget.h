/**
 * @file springmassglwidget.h
 * @brief Header file for the SpringMassGLWidget class.
 * 
 * Defines the spring-mass simulation widget that renders and simulates
 * a simple harmonic oscillator system with user interaction support.
 * 
 * @author ROCsim Team
 * @date 2025
 */

#ifndef SPRINGMASSGLWIDGET_H
#define SPRINGMASSGLWIDGET_H

#include <QOpenGLWidget>
#include <QTimer>
#include <QVector2D>
#include <QColor>
#include <QJsonObject>

/**
 * @struct SMParticle
 * @brief Represents a particle in the spring-mass system.
 * 
 * Can be either a fixed anchor point or a movable mass.
 * Uses Verlet-style position tracking for physics calculations.
 */
struct SMParticle
{
    QVector2D pos;             ///< Current position
    QVector2D prevPos;         ///< Previous position (for Verlet integration)
    QVector2D vel;             ///< Current velocity
    float mass = 2.0f;         ///< Particle mass (0 = infinite/fixed)
    bool fixed = false;        ///< Whether particle is anchored
    float radius = 10.0f;      ///< Visual radius for rendering
    QColor color = Qt::white;  ///< Particle color
};

/**
 * @struct SMSpring
 * @brief Represents a spring connecting two particles.
 * 
 * Implements Hooke's Law with damping for realistic oscillation.
 */
struct SMSpring
{
    int a;                        ///< Index of first connected particle
    int b;                        ///< Index of second connected particle
    float restLength = 150.0f;    ///< Natural length of spring
    float stiffness = 0.8f;       ///< Spring constant (k)
    float damping = 0.1f;         ///< Damping coefficient
    float currentLength = 150.0f; ///< Current stretched/compressed length
};

/**
 * @class SpringMassGLWidget
 * @brief OpenGL widget for rendering and simulating a spring-mass system.
 * 
 * Provides an interactive visualization of a simple harmonic oscillator.
 * Users can drag the mass with the mouse and adjust parameters like
 * spring stiffness, gravity, and damping through public slots.
 */
class SpringMassGLWidget : public QOpenGLWidget
{
    Q_OBJECT

public:
    explicit SpringMassGLWidget(QWidget *parent = nullptr);
    ~SpringMassGLWidget();

    void resetSystem();

    // Save/load
    QJsonObject toJson() const;
    void fromJson(const QJsonObject& root);

public slots:
    // Parameter control
    void setMass(float mass);  // Renamed from setMassWeight for consistency
    void setGravity(float strength);  // Renamed from setGravityStrength
    void setDamping(float dampingValue);
    void setSpringStiffness(float stiffness);
    void setSpringLength(float length);

    // Simulation control
    void togglePause();
    void pauseSimulation();
    void resumeSimulation();
    bool isPaused() const { return paused; }

    // Additional methods needed by MainWindow
    void setDefaultSpringStiffness(float stiffness) {
        // Update existing springs
        for (auto &spring : springs) {
            spring.stiffness = std::clamp(stiffness, 0.01f, 2.0f);
        }
    }

    // Get current values for UI synchronization
    float getHangingMass() const {
        if (particles.size() >= 2) {
            return particles.back().mass;
        }
        return 6.0f; // default
    }

    float getGravity() const {
        return gravityStrength;
    }

    float getDefaultStiffness() const {
        if (!springs.empty()) {
            return springs[0].stiffness;
        }
        return 0.8f; // default
    }

    // Reset to initial state (called by MainWindow)
    void resetToInitialState() { resetSystem(); }

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

    // Mouse interaction
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

private slots:
    void updateSimulation();

private:
    // Drawing functions
    void drawSpring(QPainter& painter, const QVector2D& start, const QVector2D& end);
    void drawMass(QPainter& painter, const QVector2D& center, float radius);
    void drawInfo(QPainter& painter);

    // Physics simulation
    void applyForces(float dt);
    void applyConstraints();
    void updatePositions(float dt);

    // Simulation state
    std::vector<SMParticle> particles;
    std::vector<SMSpring> springs;
    QTimer* updateTimer = nullptr;

    // Simulation parameters
    float gravityStrength = 980.0f;  // pixels/s²
    float globalDamping = 0.01f;     // velocity damping
    float time = 0.0f;               // simulation time

    // Interaction state
    bool isDragging = false;
    QVector2D dragOffset;
    bool paused = false;
};

#endif // SPRINGMASSGLWIDGET_H
