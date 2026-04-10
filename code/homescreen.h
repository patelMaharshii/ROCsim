/**
 * @file homescreen.h
 * @brief Header file for the homescreen class.
 * 
 * Defines the initial welcome screen that allows users to create
 * new simulations or load existing ones.
 * 
 * @author ROCsim Team
 * @date 2025
 */

#ifndef HOMESCREEN_H
#define HOMESCREEN_H

#include <QMainWindow>

namespace Ui {
class homescreen;
}

/**
 * @class homescreen
 * @brief Welcome screen for the ROCsim application.
 * 
 * Displays the ROCsim logo and provides buttons for creating
 * new particle/spring simulations or loading existing configurations.
 */
class homescreen : public QMainWindow
{
    Q_OBJECT

public:
    explicit homescreen(QWidget *parent = nullptr);
    ~homescreen();

private:
    Ui::homescreen *ui;
};

#endif // HOMESCREEN_H
