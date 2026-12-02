#include "GUI/mainwindow.h"

#include <QApplication>
#include <QCoreApplication>

int main(int argc, char* argv[])
{
    QApplication application(argc, argv);
    QCoreApplication::setApplicationName(QStringLiteral("Weather Forecast"));
    QCoreApplication::setApplicationVersion(QStringLiteral("2.0.0"));

    MainWindow window;
    window.show();
    return application.exec();
}
