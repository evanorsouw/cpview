
#include "mainwindow.h"

MainWindow::MainWindow()
{
}

void MainWindow::mousePressEvent(QMouseEvent* event)
{
}

void MainWindow::mouseMoveEvent(QMouseEvent* event)
{
}

void MainWindow::mouseReleaseEvent(QMouseEvent* event)
{
}

void MainWindow::closeEvent(QCloseEvent* event)
{
    emit terminating();
    event->accept();
}

