
#include "mainwindow.h"
#include "uielement.h"

MainWindow::MainWindow(int width, int height)
{
    _graphicsview = std::make_shared<QGraphicsView>(this);
    setCentralWidget(_graphicsview.get());
    _graphicsview->setScene(&_scene);
    _graphicsview->scale(1.0, 1.0);
    _graphicsview->rotate(0);
    _graphicsview->setSceneRect(0, 0, width, height);

    auto item = new gui::UIElement(nullptr);
    _scene.addItem(item);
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

