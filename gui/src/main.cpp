
#include <qapplication.h>
#include "mainwindow.h" 

int main(int argc, char* argv[])
{
    QApplication a(argc, argv);

    MainWindow mainwindow(2000,800);

    mainwindow.show();

    return a.exec();
}