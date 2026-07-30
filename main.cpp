#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    
    // Check if a file path was provided as a command line argument
    if (argc > 1) {
        QString filePath = QString::fromUtf8(argv[1]);
        w.loadFile(filePath);
    }
    
    w.showMaximized();
    return a.exec();
}
