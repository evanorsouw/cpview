
#include "mainwindow.h"

#include "adder.h"
#include "alu.h"
#include "and.h"
#include "or.h"
#include "buffer.h"
#include "clockedlatch.h"
#include "mux.h"
#include "uielement.h"
#include "xor.h"

MainWindow::MainWindow(int width, int height)
{
    _graphicsview = std::make_shared<QGraphicsView>(this);
    setCentralWidget(_graphicsview.get());
    _graphicsview->setScene(&_scene);
    _graphicsview->scale(1.0, 1.0);
    _graphicsview->rotate(0);
    _graphicsview->setSceneRect(0, 0, width, height);

    auto scale = 20;

    auto w1 = std::make_shared<UIConnection>(ConnectionType::Wire, "label");
    auto item1 = new gui::Adder(nullptr);
    item1->setPosition(50, 60);
    item1->setScale(scale);
    _scene.addItem(item1);

    auto item2 = new gui::Mux(nullptr);
    item2->setPosition(250, 60);
    item2->setScale(scale);
    _scene.addItem(item2);

    auto item3 = new gui::ClockedLatch(nullptr);
    item3->setPosition(550, 60);
    item3->setScale(scale);
    _scene.addItem(item3);

    auto item4 = new gui::And(nullptr);
    item4->setPosition(50, 260);
    item4->setScale(scale);
    _scene.addItem(item4);

    auto item5 = new gui::Or(nullptr);
    item5->setPosition(150, 260);
    item5->setScale(scale);
    _scene.addItem(item5);

    auto item6 = new gui::Xor(nullptr);
    item6->setPosition(250, 260);
    item6->setScale(scale);
    _scene.addItem(item6);

    auto item7 = new gui::Buffer(nullptr);
    item7->setPosition(350, 260);
    item7->setScale(scale);
    _scene.addItem(item7);

    auto item8 = new gui::Alu(nullptr);
    item8->setPosition(550, 260);
    item8->setScale(scale);
    _scene.addItem(item8);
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

