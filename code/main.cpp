/**
 * @file main.cpp
 * @brief Application entry point for ROCsim.
 * 
 * Initializes the Qt application, loads stylesheets, sets up
 * translation support, and displays the homescreen.
 * 
 * @author ROCsim Team
 * @date 2025
 */

#include "mainwindow.h"
#include "homescreen.h"

#include <QApplication>
#include <QLocale>
#include <QTranslator>
#include <QFile>
#include <QStyleFactory>
#include <QIcon>

/**
 * @brief Application entry point.
 * @param argc Argument count
 * @param argv Argument values
 * @return Exit code (0 for success)
 */
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setWindowIcon(QIcon("ROCsim_logo.png"));

    // Force Fusion style to ensure QSS works correctly across platforms
    app.setStyle(QStyleFactory::create("Fusion"));
    
    // Load custom stylesheet
    QFile styleSheetFile("style.qss");
    if (styleSheetFile.open(QFile::ReadOnly))
    {
        QString styleSheet = QLatin1String(styleSheetFile.readAll());
        app.setStyleSheet(styleSheet);
        qDebug() << "Successfully loaded style.qss";
    }
    else
    {
        qWarning() << "Failed to load style.qss - using default styling";
    }

    // Translation system for multi-language support
    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages)
    {
        const QString baseName = "HelloWorld_" + QLocale(locale).name();
        if (translator.load(":/i18n/" + baseName))
        {
            app.installTranslator(&translator);
            break;
        }
    }

    // Show homescreen first (user can create simulation or load existing)
    homescreen h;
    h.show();
    return app.exec();
}
