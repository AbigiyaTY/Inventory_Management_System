#include "mainwindow.h"

#include <QApplication>
#include <QCoreApplication>
#include <QResource>

int main(int argc, char *argv[])
{
    QApplication application(argc, argv);
    QCoreApplication::setOrganizationName(QStringLiteral("Tomas Bata University"));
    QCoreApplication::setApplicationName(QStringLiteral("ZlinTouristManager"));

    Q_INIT_RESOURCE(resources);

    MainWindow window;
    window.show();
    return application.exec();
}
