/**
 * @file triangleglwidget.cpp
 * @brief Implementation of the TriangleGLWidget class.
 * 
 * Provides a simple OpenGL rendering example using immediate mode
 * to draw a colored triangle.
 * 
 * @author ROCsim Team
 * @date 2025
 */

#include "triangleglwidget.h"

/**
 * @brief Construct the TriangleGLWidget.
 * @param parent Parent widget
 */
TriangleGLWidget::TriangleGLWidget(QWidget *parent)
    : QOpenGLWidget(parent)
{
}

/**
 * @brief Destructor for TriangleGLWidget.
 */
TriangleGLWidget::~TriangleGLWidget() {}

/**
 * @brief Initialize OpenGL settings.
 * 
 * Called automatically when the OpenGL context is created.
 * Sets up the clear color and initializes OpenGL functions.
 */
void TriangleGLWidget::initializeGL()
{
    initializeOpenGLFunctions(); // Initialize Qt OpenGL function bindings

    // Set background color to cyan
    glClearColor(0.5f, 1.0f, 1.0f, 1.0f);
}

/**
 * @brief Render the triangle.
 * 
 * Called each frame to draw the scene. Uses immediate mode OpenGL
 * to render a triangle with per-vertex colors.
 */
void TriangleGLWidget::paintGL()
{
    // Clear the frame buffer
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw triangle using immediate mode (deprecated but simple)
    glBegin(GL_TRIANGLES);
    
    // Top vertex - red
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 0.707f, 0.0f);

    // Bottom left vertex - green
    glColor3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-0.5f, -0.5f, 0.0f);

    // Bottom right vertex - blue
    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex3f(0.5f, -0.5f, 0.0f);
    
    glEnd();
}
