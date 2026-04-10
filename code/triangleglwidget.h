/**
 * @file triangleglwidget.h
 * @brief Header file for the TriangleGLWidget class.
 * 
 * Defines a simple OpenGL widget that renders a colored triangle.
 * Used for testing OpenGL functionality and as a template.
 * 
 * @author ROCsim Team
 * @date 2025
 */

#ifndef TRIANGLEGLWIDGET_H
#define TRIANGLEGLWIDGET_H

#include <QObject>
#include <QOpenGLFunctions>
#include <QOpenGLWidget>

/**
 * @class TriangleGLWidget
 * @brief Simple OpenGL widget displaying a colored triangle.
 * 
 * Demonstrates basic OpenGL rendering with Qt. Renders a single
 * triangle with red, green, and blue vertices.
 */
class TriangleGLWidget : public QOpenGLWidget, protected QOpenGLFunctions
{
    Q_OBJECT
public:
    TriangleGLWidget(QWidget *parent = nullptr);
    ~TriangleGLWidget();

protected:
    // Called automatically when OpenGL context is created to initialize GL state
    void initializeGL();

    // Called every time the widget must redraw to paint the triangle
    void paintGL();
};

#endif // TRIANGLEGLWIDGET_H
