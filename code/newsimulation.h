/**
 * @file newsimulation.h
 * @brief Header file for the newsimulation dialog class.
 * 
 * Defines a dialog for creating new simulations or loading existing
 * simulation configuration files.
 * 
 * @author ROCsim Team
 * @date 2025
 */

#ifndef NEWSIMULATION_H
#define NEWSIMULATION_H

#include <QDialog>

namespace Ui
{
    class newsimulation;
}

/**
 * @class newsimulation
 * @brief Dialog for creating or loading simulations.
 * 
 * Provides options for creating new particle/spring simulations
 * or loading existing simulation configurations from JSON files.
 */
class newsimulation : public QDialog
{
    Q_OBJECT

public:
    explicit newsimulation(QWidget *parent = nullptr);
    ~newsimulation();

signals:
    void simulationSelected(const QString& filePath);
    void newParticleSimulation();
    void newSpringSimulation();

private slots:
    void on_pushButton_2_clicked();
    void onPushButtonNewSimulationClicked();

private:
    Ui::newsimulation *ui;

    void showFiles();
};

#endif // NEWSIMULATION_H
