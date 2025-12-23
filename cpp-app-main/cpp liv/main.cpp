#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[]) {
    // Point d'entree Qt : lance l'UI principale.
    QApplication app(argc, argv);
    MainWindow window;
    window.show();
    return app.exec();
}
