/**
 * @file newsimulation.cpp
 * @brief Implementation of the newsimulation dialog class.
 * 
 * This file provides a dialog for creating new simulations or loading
 * existing simulation files. Users can choose between particle or spring
 * simulations, or browse for JSON configuration files.
 * 
 * @author ROCsim Team
 * @date 2025
 */

#include "newsimulation.h"
#include "ui_newsimulation.h"

#include <QFileDialog>
#include <QPixmap>
#include <QUrl>
#include <iostream>
#include <stdexcept>

/**
 * @brief Construct the new simulation dialog.
 * @param parent Parent widget for the dialog
 * 
 * Initializes the dialog UI, loads the ROCsim logo, and connects
 * button signals for creating new simulations or loading existing ones.
 */
newsimulation::newsimulation(QWidget *parent)
    : QDialog(parent), ui(new Ui::newsimulation)
{
    try {
        ui->setupUi(this);
        this->setFixedSize(750, 500);

        // Show ROCsim picture - load from resources
        QPixmap pic(":/picture/ROCsim_logo.png");
        if (!pic.isNull()) {
            ui->rocsim_pic->setPixmap(pic.scaled(500, 500, Qt::KeepAspectRatio));
        } else {
            qWarning() << "Failed to load ROCsim logo";
        }
        
        // Connect button signals
        connect(ui->pushButton, &QPushButton::clicked, this, &newsimulation::onPushButtonNewSimulationClicked);
        connect(ui->pushButton_2, &QPushButton::clicked, this, &newsimulation::on_pushButton_2_clicked);
    } catch (const std::exception &e) {
        qCritical() << "Failed to initialize newsimulation dialog:" << e.what();
    }
}

/**
 * @brief Destructor for the newsimulation dialog.
 * 
 * Cleans up the UI resources.
 */
newsimulation::~newsimulation()
{
    delete ui;
}

/**
 * @brief Handle new particle simulation button click.
 * 
 * Emits the newParticleSimulation signal and closes the dialog.
 */
void newsimulation::onPushButtonNewSimulationClicked() {
    emit newParticleSimulation();
    accept();  // Close dialog with accepted result
}

// Open file browser dialog to let user select a JSON file
void newsimulation::showFiles()
{
    QString filePath = QFileDialog::getOpenFileName(
        this,                                      // Parent widget (e.g., your main window)
        tr("Open File"),                           // Dialog title
        QDir::homePath(),                          // Default directory to open
        tr("JSON Files (*.json);;All Files (*.*)") // File filters
        );

    if (!filePath.isEmpty()) {
        std::cout << "File selected: " << filePath.toStdString() << std::endl;

        // Emit the signal to notify other parts of the program
        emit simulationSelected(filePath);

        accept();
    }
}


/**
 * @brief Handle load simulation button click.
 * 
 * Opens the file browser dialog to select an existing simulation file.
 */
void newsimulation::on_pushButton_2_clicked()
{
    showFiles();
}
