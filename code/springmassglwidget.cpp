/**
 * @file springmassglwidget.cpp
 * @brief Implementation of the SpringMassGLWidget class.
 * 
 * This file contains the spring-mass simulation implementation including:
 * - Hooke's Law physics for spring behavior
 * - Gravity and damping forces
 * - Mouse interaction for dragging the mass
 * - Visual rendering of spring coils and mass
 * - JSON serialization for save/load functionality
 * 
 * @author ROCsim Team
 * @date 2025
 */

#include "springmassglwidget.h"
#include <QPainter>
#include <QPainterPath>
#include <QDebug>
#include <QMouseEvent>
#include <cmath>
#include <algorithm>
#include <stdexcept>

/**
 * @brief Construct the SpringMassGLWidget.
 * @param parent Parent widget
 * 
 * Initializes the widget, sets up the animation timer at 60 FPS,
 * and creates the initial spring-mass system configuration.
 */
SpringMassGLWidget::SpringMassGLWidget(QWidget *parent)
    : QOpenGLWidget(parent)
{
    setMouseTracking(true);
    setMinimumSize(400, 400);

    // Setup timer for animation (60 FPS target)
    updateTimer = new QTimer(this);
    connect(updateTimer, &QTimer::timeout, this, &SpringMassGLWidget::updateSimulation);
    updateTimer->start(16); // ~60 FPS

    // Initialize the spring-mass system
    resetSystem();
}

/**
 * @brief Destructor for SpringMassGLWidget.
 * 
 * Stops and cleans up the animation timer.
 */
SpringMassGLWidget::~SpringMassGLWidget()
{
    if (updateTimer) {
        updateTimer->stop();
        delete updateTimer;
        updateTimer = nullptr;
    }
}

/**
 * @brief Reset the spring-mass system to its initial configuration.
 * 
 * Creates a new anchor point at the top center and a hanging mass
 * connected by a spring. All physics state is reset to defaults.
 */
void SpringMassGLWidget::resetSystem()
{
    // Clear existing particles and springs
    particles.clear();
    springs.clear();

    // Setup dimensions - center anchor horizontally
    const float centerX = width() > 0 ? width() * 0.5f : 200.0f;
    const float startY = 50.0f;           // Anchor at top
    const float massY = startY + 150.0f;  // Initial mass position below anchor

    // Create anchor point (fixed)
    SMParticle anchor;
    anchor.pos = QVector2D(centerX, startY);
    anchor.prevPos = anchor.pos;
    anchor.mass = 0.0f; // Infinite mass (fixed)
    anchor.fixed = true;
    anchor.radius = 10.0f;
    anchor.color = Qt::green;
    particles.push_back(anchor);

    // Create mass particle
    SMParticle mass;
    mass.pos = QVector2D(centerX, massY);
    mass.prevPos = mass.pos;
    mass.mass = 6.0f; // Default mass
    mass.fixed = false;
    mass.radius = 25.0f;
    mass.color = QColor(200, 140, 40); // Orange-brown
    particles.push_back(mass);

    // Create spring between anchor and mass
    SMSpring spring;
    spring.a = 0; // Anchor index
    spring.b = 1; // Mass index
    spring.restLength = 150.0f; // Initial length
    spring.stiffness = 0.35f; // Spring constant (35% default from UI)
    spring.damping = 0.1f; // Damping factor
    springs.push_back(spring);

    // Reset simulation state
    time = 0.0f;
    paused = false;
}

/**
 * @brief Initialize OpenGL settings.
 * 
 * Sets up the black background and enables alpha blending for
 * smooth rendering of the spring visualization.
 */
void SpringMassGLWidget::initializeGL()
{
    // Setup OpenGL state for 2D rendering
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // Black background
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

/**
 * @brief Handle widget resize events.
 * @param w New width in pixels
 * @param h New height in pixels
 * 
 * Updates the OpenGL viewport and projection matrix. Also adjusts
 * the anchor position to remain centered horizontally.
 */
void SpringMassGLWidget::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, w, h, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);

    // If particles exist, adjust anchor position to center
    if (!particles.empty() && particles[0].fixed) {
        particles[0].pos.setX(w * 0.5f);
        particles[0].prevPos = particles[0].pos;
    }
}

/**
 * @brief Main rendering function called each frame.
 * 
 * Draws the spring coil, anchor point, hanging mass, and
 * simulation info text using QPainter for high-quality 2D rendering.
 */
void SpringMassGLWidget::paintGL()
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // Clear background
    painter.fillRect(rect(), Qt::black);

    if (particles.size() < 2) return;

    const auto& anchor = particles[0];
    const auto& mass = particles[1];

    // Draw spring as a coil
    drawSpring(painter, anchor.pos, mass.pos);

    // Draw anchor point
    painter.setBrush(anchor.color);
    painter.setPen(QPen(Qt::white, 2));
    painter.drawEllipse(QPointF(anchor.pos.x(), anchor.pos.y()),
                        anchor.radius, anchor.radius);

    // Draw mass as a rectangle with hanging hook
    drawMass(painter, mass.pos, mass.radius);

    // Draw info text
    drawInfo(painter);
}

/**
 * @brief Draw a spring as a coil between two points.
 * @param painter QPainter reference for drawing
 * @param start Starting point (anchor position)
 * @param end Ending point (mass position)
 * 
 * Renders a sinusoidal coil pattern that stretches/compresses
 * based on the distance between the two points.
 */
void SpringMassGLWidget::drawSpring(QPainter& painter, const QVector2D& start, const QVector2D& end)
{
    const int coils = 12;
    const float amplitude = 15.0f;

    QPainterPath path;
    QVector2D dir = end - start;
    float length = dir.length();

    if (length < 1.0f) return;

    QVector2D unit = dir.normalized();
    QVector2D normal(-unit.y(), unit.x());

    // Create coil path
    for (int i = 0; i <= 100; ++i) {
        float t = i / 100.0f;
        float phase = t * coils * 2.0f * M_PI;
        float offset = sin(phase) * amplitude * (1.0f - t * 0.3f);

        float x = start.x() + unit.x() * length * t + normal.x() * offset;
        float y = start.y() + unit.y() * length * t + normal.y() * offset;

        if (i == 0) {
            path.moveTo(x, y);
        } else {
            path.lineTo(x, y);
        }
    }

    painter.setPen(QPen(Qt::white, 3));
    painter.setBrush(Qt::NoBrush);
    painter.drawPath(path);
}

/**
 * @brief Draw the hanging mass as a rounded rectangle with hook.
 * @param painter QPainter reference for drawing
 * @param center Center position of the mass
 * @param radius Base radius for sizing the mass visual
 */
void SpringMassGLWidget::drawMass(QPainter& painter, const QVector2D& center, float radius)
{
    float width = radius * 1.8f;
    float height = radius * 1.2f;

    QRectF massRect(center.x() - width/2, center.y() - height/2, width, height);

    // Draw mass body
    painter.setBrush(QColor(200, 140, 40));
    painter.setPen(QPen(Qt::white, 2));
    painter.drawRoundedRect(massRect, 5, 5);

    // Draw hanging hook
    painter.setPen(QPen(Qt::white, 2));
    painter.drawLine(QPointF(center.x(), center.y() - height/2),
                     QPointF(center.x(), center.y() - height/2 - 10));

    // Draw mass label
    painter.setPen(Qt::white);
    painter.drawText(massRect.center() + QPointF(30, 0), QString("Mass: %1").arg(particles[1].mass, 0, 'f', 1));
}

/**
 * @brief Draw simulation information overlay.
 * @param painter QPainter reference for drawing
 * 
 * Displays spring length, velocity, simulation time, and pause state.
 */
void SpringMassGLWidget::drawInfo(QPainter& painter)
{
    painter.setPen(Qt::white);
    painter.setFont(QFont("Arial", 10));

    QStringList info;
    if (!springs.empty()) {
        info << QString("Spring Length: %1").arg(springs[0].currentLength, 0, 'f', 1);
    }
    if (particles.size() > 1) {
        info << QString("Velocity: %1").arg(particles[1].vel.length(), 0, 'f', 1);
    }
    info << QString("Time: %1s").arg(time, 0, 'f', 1);
    info << (paused ? "PAUSED" : "RUNNING");

    int y = 20;
    for (const QString& text : info) {
        painter.drawText(10, y, text);
        y += 20;
    }
}

/**
 * @brief Update simulation state (called by timer).
 * 
 * Advances the physics simulation by one time step, applying forces,
 * constraints, and updating positions. Triggers a repaint afterward.
 */
void SpringMassGLWidget::updateSimulation()
{
    if (paused || particles.size() < 2) return;

    const float dt = 0.016f; // 60 FPS
    time += dt;

    // Update physics
    applyForces(dt);
    applyConstraints();
    updatePositions(dt);

    // Calculate current spring length
    if (!springs.empty()) {
        QVector2D delta = particles[1].pos - particles[0].pos;
        springs[0].currentLength = delta.length();
    }

    update(); // Trigger repaint
}

/**
 * @brief Apply physics forces to particles.
 * @param dt Time step in seconds
 * 
 * Calculates and applies gravity force and spring force (Hooke's Law)
 * to the hanging mass. Uses Euler integration for velocity updates.
 */
void SpringMassGLWidget::applyForces(float dt)
{
    if (particles.size() < 2) return;

    auto& mass = particles[1]; // Only mass moves

    // Gravity force
    QVector2D gravityForce(0.0f, gravityStrength * mass.mass);

    // Spring force (Hooke's Law)
    QVector2D springForce(0.0f, 0.0f);
    if (!springs.empty()) {
        const auto& spring = springs[0];
        const auto& anchor = particles[0];

        QVector2D delta = mass.pos - anchor.pos;
        float currentLength = delta.length();

        if (currentLength > 0.001f) {
            // Hooke's Law: F = -k * (currentLength - restLength)
            float stretch = currentLength - spring.restLength;
            QVector2D forceDir = delta.normalized();
            springForce = -forceDir * (spring.stiffness * stretch);

            // Add damping force (proportional to velocity)
            QVector2D relativeVel = mass.vel; // Anchor has zero velocity
            float dampingForce = spring.damping * QVector2D::dotProduct(relativeVel, forceDir);
            springForce -= forceDir * dampingForce;
        }
    }

    // Total force
    QVector2D totalForce = gravityForce + springForce;

    // Acceleration = F/m
    QVector2D acceleration = totalForce / mass.mass;

    // Update velocity (Euler integration)
    mass.vel += acceleration * dt;

    // Apply global damping
    mass.vel *= (1.0f - globalDamping * dt);
}

/**
 * @brief Apply boundary constraints to keep mass within widget bounds.
 * 
 * Bounces the mass off walls with energy loss to prevent it from
 * leaving the visible area.
 */
void SpringMassGLWidget::applyConstraints()
{
    auto& mass = particles[1];

    // Boundary constraints
    float left = 50.0f;
    float right = width() - 50.0f;
    float top = 50.0f;
    float bottom = height() - 50.0f;

    if (mass.pos.x() < left) {
        mass.pos.setX(left);
        mass.vel.setX(-mass.vel.x() * 0.5f); // Bounce with energy loss
    } else if (mass.pos.x() > right) {
        mass.pos.setX(right);
        mass.vel.setX(-mass.vel.x() * 0.5f);
    }

    if (mass.pos.y() < top) {
        mass.pos.setY(top);
        mass.vel.setY(-mass.vel.y() * 0.5f);
    } else if (mass.pos.y() > bottom) {
        mass.pos.setY(bottom);
        mass.vel.setY(-mass.vel.y() * 0.5f);
    }
}

/**
 * @brief Update particle positions based on velocity.
 * @param dt Time step in seconds
 * 
 * Simple Euler integration for position update.
 */
void SpringMassGLWidget::updatePositions(float dt)
{
    auto& mass = particles[1];

    // Simple Euler integration for position
    mass.pos += mass.vel * dt;
}

/**
 * @brief Handle mouse press events for mass dragging.
 * @param event Mouse event containing click position and button
 * 
 * Initiates dragging if the user clicks near the hanging mass.
 */
void SpringMassGLWidget::mousePressEvent(QMouseEvent* event)
{
    if (event->button() != Qt::LeftButton || particles.size() < 2) {
        QOpenGLWidget::mousePressEvent(event);
        return;
    }

    auto& mass = particles[1];
    QPointF mousePos = event->pos();
    QVector2D mouseVec(mousePos.x(), mousePos.y());

    // Check if clicking near the mass
    float distance = (mouseVec - mass.pos).length();
    if (distance <= mass.radius * 1.5f) {
        isDragging = true;
        dragOffset = mass.pos - mouseVec;
        mass.vel = QVector2D(0, 0); // Stop motion when grabbed
        event->accept();
    } else {
        QOpenGLWidget::mousePressEvent(event);
    }
}

void SpringMassGLWidget::mouseMoveEvent(QMouseEvent* event)
{
    if (!isDragging || particles.size() < 2) {
        QOpenGLWidget::mouseMoveEvent(event);
        return;
    }

    auto& mass = particles[1];
    QPointF mousePos = event->pos();

    // Update mass position to follow mouse
    mass.pos = QVector2D(mousePos.x(), mousePos.y()) + dragOffset;
    mass.prevPos = mass.pos; // Prevent velocity buildup

    // Apply boundary constraints while dragging
    float left = 50.0f;
    float right = width() - 50.0f;
    float top = 50.0f;
    float bottom = height() - 50.0f;

    mass.pos.setX(std::clamp(mass.pos.x(), left, right));
    mass.pos.setY(std::clamp(mass.pos.y(), top, bottom));

    update(); // Immediate visual feedback
    event->accept();
}

void SpringMassGLWidget::mouseReleaseEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton && isDragging) {
        isDragging = false;
        event->accept();
    } else {
        QOpenGLWidget::mouseReleaseEvent(event);
    }
}

// Public slots for parameter control
void SpringMassGLWidget::setMass(float massValue)
{
    if (particles.size() > 1) {
        particles[1].mass = std::max(0.1f, massValue);
        particles[1].radius = 15.0f + massValue * 2.0f; // Scale radius with mass
    }
}

void SpringMassGLWidget::setSpringStiffness(float stiffness)
{
    if (!springs.empty()) {
        springs[0].stiffness = std::clamp(stiffness, 0.01f, 10.0f);
    }
}

void SpringMassGLWidget::setSpringLength(float length)
{
    if (!springs.empty()) {
        springs[0].restLength = std::max(50.0f, std::min(400.0f, length));
    }
}

void SpringMassGLWidget::setGravity(float strength)
{
    gravityStrength = std::clamp(strength, 0.0f, 5000.0f);
}

void SpringMassGLWidget::setDamping(float dampingValue)
{
    globalDamping = std::clamp(dampingValue, 0.0f, 1.0f);
    if (!springs.empty()) {
        springs[0].damping = globalDamping * 5.0f; // Scale for spring damping
    }
}

void SpringMassGLWidget::togglePause()
{
    paused = !paused;
    update(); // Update display to show pause state
}

void SpringMassGLWidget::pauseSimulation()
{
    paused = true;
}

void SpringMassGLWidget::resumeSimulation()
{
    paused = false;
}

/**
 * @brief Serialize the spring-mass system state to JSON.
 * @return QJsonObject containing mass position, velocity, spring parameters
 */
QJsonObject SpringMassGLWidget::toJson() const
{
    try {
        QJsonObject root;
        root["type"] = "springs";

        // Serialize mass particle data
        if (particles.size() > 1) {
            QJsonObject massObj;
            const auto& mass = particles[1];
            massObj["x"] = mass.pos.x();
            massObj["y"] = mass.pos.y();
            massObj["vx"] = mass.vel.x();
            massObj["vy"] = mass.vel.y();
            massObj["mass"] = mass.mass;
            root["mass"] = massObj;
        }

        // Serialize spring parameters
        if (!springs.empty()) {
            QJsonObject springObj;
            const auto& spring = springs[0];
            springObj["restLength"] = spring.restLength;
            springObj["stiffness"] = spring.stiffness;
            springObj["damping"] = spring.damping;
            root["spring"] = springObj;
        }

        // Serialize global simulation parameters
        root["gravity"] = gravityStrength;
        root["globalDamping"] = globalDamping;
        root["paused"] = paused;
        root["time"] = time;

        return root;
    } catch (const std::exception &e) {
        qWarning() << "Failed to serialize spring system to JSON:" << e.what();
        return QJsonObject();
    }
}

/**
 * @brief Deserialize the spring-mass system state from JSON.
 * @param root QJsonObject containing the saved state
 */
void SpringMassGLWidget::fromJson(const QJsonObject& root)
{
    try {
        // Reset to clean state before loading
        resetSystem();

        // Load mass particle data
        if (particles.size() > 1 && root.contains("mass")) {
            QJsonObject massObj = root["mass"].toObject();
            auto& mass = particles[1];
            mass.pos = QVector2D(
                static_cast<float>(massObj["x"].toDouble()),
                static_cast<float>(massObj["y"].toDouble()));
            mass.vel = QVector2D(
                static_cast<float>(massObj["vx"].toDouble()),
                static_cast<float>(massObj["vy"].toDouble()));
            mass.mass = static_cast<float>(massObj["mass"].toDouble());
            mass.radius = 15.0f + mass.mass * 2.0f;
        }

        // Load spring parameters
        if (!springs.empty() && root.contains("spring")) {
            QJsonObject springObj = root["spring"].toObject();
            auto& spring = springs[0];
            spring.restLength = static_cast<float>(springObj["restLength"].toDouble());
            spring.stiffness = static_cast<float>(springObj["stiffness"].toDouble());
            spring.damping = static_cast<float>(springObj["damping"].toDouble());
        }

        // Load global simulation parameters with defaults
        if (root.contains("gravity")) {
            gravityStrength = static_cast<float>(root["gravity"].toDouble());
        }

        if (root.contains("globalDamping")) {
            globalDamping = static_cast<float>(root["globalDamping"].toDouble());
        }

        if (root.contains("paused")) {
            paused = root["paused"].toBool();
        }

        if (root.contains("time")) {
            time = static_cast<float>(root["time"].toDouble());
        }

        update();
        qDebug() << "Spring-mass system loaded from JSON";
    } catch (const std::exception &e) {
        qWarning() << "Failed to load spring system from JSON:" << e.what();
        resetSystem(); // Reset to default on failure
    }
}
