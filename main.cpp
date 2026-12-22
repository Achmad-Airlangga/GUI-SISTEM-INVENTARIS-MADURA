#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("Sistem Inventaris Warung Madura");

    MainWindow jendela;
    jendela.show();
    return app.exec();
}
