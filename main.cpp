#include "mainwindow.h"

#include <QApplication>

// Menyiapkan aplikasi Qt, menampilkan jendela utama, dan menjalankan event loop.
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("Sistem Inventaris Warung Madura");

    MainWindow jendela;
    jendela.show();
    return app.exec();
}
