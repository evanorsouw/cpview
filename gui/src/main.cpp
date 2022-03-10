
#include <qapplication.h>
#include "mainwindow.h" 

int main(int argc, char* argv[])
{
    QApplication a(argc, argv);

    MainWindow mainwindow(1200,600);

    mainwindow.show();

    return a.exec();
}