
#include "mainwindow.h"

#include "adder.h"
#include "alu.h"
#include "and.h"
#include "or.h"
#include "buffer.h"
#include "block.h"
#include "mux.h"
#include "uielement.h"
#include "xor.h"

MainWindow::MainWindow(int width, int height)
{
    auto scale = 2;
    _graphicsview = std::make_shared<QGraphicsView>(this);
    setCentralWidget(_graphicsview.get());
    _graphicsview->setScene(&_scene);
    //_graphicsview->scale(scale, scale);
    _graphicsview->rotate(0);
    _graphicsview->setSceneRect(0, 0, width, height);

    QImage backgroundImg(20, 20, QImage::Format_RGB32);
    backgroundImg.fill(QColor::fromRgb(255, 255, 255));
    QPainter painter(&backgroundImg);
    painter.setRenderHint(QPainter::Antialiasing);
    auto penWidth = 1;
    auto backgroundpen = QPen(QColor::fromRgb(200, 200, 200), penWidth);
    painter.setPen(backgroundpen);
    painter.drawLine(QPointF(-penWidth / 2, -penWidth / 2), QPointF(backgroundImg.width(), -penWidth / 2));
    painter.drawLine(QPointF(-penWidth / 2, -penWidth / 2), QPointF(-penWidth / 2, backgroundImg.height()));
    QBrush brush(backgroundImg);
    _graphicsview->setBackgroundBrush(brush);

    //addTestElements();
    addElements();
}

void MainWindow::addElements()
{
    auto cpch = gui::UIConnection::create(gui::ConnectionType::Vector, "PCH");
    auto cpcl = gui::UIConnection::create(gui::ConnectionType::Vector, "PCL");
    auto csph = gui::UIConnection::create(gui::ConnectionType::Vector, "SPH");
    auto cspl = gui::UIConnection::create(gui::ConnectionType::Vector, "SPL");
    auto cpc = gui::UIConnection::merge({ cpch, cpcl }, "PC");
    auto csp = gui::UIConnection::merge({ csph, cspl }, "SP");
    auto ct1 = gui::UIConnection::create(gui::ConnectionType::Vector, "T1");
    auto ct2h = gui::UIConnection::create(gui::ConnectionType::Vector, "T2H");
    auto ct2l = gui::UIConnection::create(gui::ConnectionType::Vector, "T2L");
    auto ct2 = gui::UIConnection::merge({ ct2h, ct2l }, "T2");
    auto cx = gui::UIConnection::create(gui::ConnectionType::Vector, "X");
    auto cy = gui::UIConnection::create(gui::ConnectionType::Vector, "Y");

    auto cgnd = gui::UIConnection::create(gui::ConnectionType::Wire, "GND");

    auto latchpc = new gui::Block("PC", 5, 2);
    latchpc->configureSide(gui::ConnectionSide::Top, { 1,1 })
        .setCenterPosition(12, 20)
        .addConnection(cgnd, "0:15", gui::ConnectionDirection::In, gui::ConnectionFlags::Inverted | gui::ConnectionFlags::Clocked, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "0:7", gui::ConnectionDirection::Out, gui::ConnectionSide::Top, 0)
        .addConnection(cgnd, "8:15", gui::ConnectionDirection::Out, gui::ConnectionSide::Top, 1);
    auto latchsp = new gui::Block(5, 2);
    latchsp->configureSide(gui::ConnectionSide::Top, { 1,1 })
        .setTopLeftPosition(latchpc->getTopRight(1, 0))
        .addConnection(cgnd, "0:15", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "0:7", gui::ConnectionDirection::Out, gui::ConnectionSide::Top, 0)
        .addConnection(cgnd, "8:15", gui::ConnectionDirection::Out, gui::ConnectionSide::Top, 1);
    auto latcht1 = new gui::Block(5, 2);
    latcht1->configureSide(gui::ConnectionSide::Top, { 1,1 })
        .setTopLeftPosition(latchsp->getTopRight(1, 0))
        .addConnection(cgnd, "0:15", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "0:7", gui::ConnectionDirection::Out, gui::ConnectionSide::Top, 0)
        .addConnection(cgnd, "8:15", gui::ConnectionDirection::Out, gui::ConnectionSide::Top, 1);
    auto latcht2h = new gui::Block(3, 2);
    latcht2h->setTopLeftPosition(latcht1->getTopRight(1, 0))
        .addConnection(cgnd, "0:7", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "0:7", gui::ConnectionDirection::Out, gui::ConnectionSide::Top, 0);
    auto latcht2l = new gui::Block(3, 2);
    latcht2l->setTopLeftPosition(latcht2h->getTopRight(0, 0))
        .addConnection(cgnd, "0:7", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "0:7", gui::ConnectionDirection::Out, gui::ConnectionSide::Top, 0);
    auto latchx = new gui::Block(3, 2);
    latchx->configureSide(gui::ConnectionSide::Top, { 1,1 })
        .setTopLeftPosition(latcht2l->getTopRight(1, 0))
        .addConnection(cgnd, "0:7", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "0:7", gui::ConnectionDirection::Out, gui::ConnectionSide::Top, 0);
    auto latchy = new gui::Block(3, 2);
    latchy->configureSide(gui::ConnectionSide::Top, { 1,1 })
        .setTopLeftPosition(latchx->getTopRight(1, 0))
        .addConnection(cgnd, "0:7", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "0:7", gui::ConnectionDirection::Out, gui::ConnectionSide::Top, 0);
    auto latcha = new gui::Block(3, 2);
    latcha->configureSide(gui::ConnectionSide::Top, { 1,1 })
        .setTopLeftPosition(latchy->getTopRight(1, 0))
        .addConnection(cgnd, "0:7", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "0:7", gui::ConnectionDirection::Out, gui::ConnectionSide::Top, 0);

    auto muxnextadd = new gui::Mux("nextadd", 5, 2);
    muxnextadd->setCenterPosition(6, 8)
        .setOrientation(gui::Orientation::Right)
        .addConnection(cgnd, "select", gui::ConnectionDirection::In, gui::ConnectionSide::Left)
        .addConnection(cgnd, "i0", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "i1", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "i2", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "i3", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom);

    auto cmuxcin = gui::UIConnection::create(gui::ConnectionType::Wire, "cin");
    auto muxcin = new gui::Mux(3, 1);
    muxcin->setCenterPosition(38, 8)
        .setOrientation(gui::Orientation::Left)
        .addConnection(cgnd, "", gui::ConnectionDirection::In, gui::ConnectionSide::Left).route(0)
        .addConnection(cgnd, "0", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "1", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "2", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cmuxcin, "", gui::ConnectionDirection::Out, gui::ConnectionSide::Top);

    auto muxseladdr = new gui::Mux(5, 2);
    muxseladdr->setCenterPosition(22, 12)
        .addConnection(cgnd, "select", gui::ConnectionDirection::In, gui::ConnectionSide::Left)
        .addConnection(cpc, "i0", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(csp, "i1", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(ct1, "i2", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(ct2, "i3", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom);

    auto muxseladdroff = new gui::Mux(5, 2);
    muxseladdroff->setCenterPosition(30, muxseladdr->getCenterY())
        .addConnection(cgnd, "select", gui::ConnectionDirection::In, gui::ConnectionSide::Left)
        .addConnection(cgnd, "i0", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "i1", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cx, "i2", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cy, "i3", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom);

    auto muxalua = new gui::Mux("alu-a", 9, 2);
    muxalua->setCenterPosition(46, muxseladdr->getCenterY())
        .addConnection(cgnd, "select", gui::ConnectionDirection::In, gui::ConnectionSide::Right)
        .addConnection(cpch, "i0", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cpcl, "i1", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(csph, "i2", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cspl, "i3", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(ct2h, "i4", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(ct2l, "i5", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cx, "i6", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cy, "i7", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom);

    auto muxt2h = new gui::Mux(2.5, 1);
    muxt2h->setCenterPosition(latcht2h->getCenterPosition(0, 5))
        .addConnection(cgnd, "", gui::ConnectionDirection::In, gui::ConnectionSide::Left)
        .addConnection(cgnd, "0", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "1", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom);

    auto muxt2l = new gui::Mux(2.5, 1);
    muxt2l->setCenterPosition(latcht2l->getCenterPosition(0, 5))
        .addConnection(cgnd, "", gui::ConnectionDirection::In, gui::ConnectionSide::Right)
        .addConnection(cgnd, "0", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "1", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom);

    auto addaddr = new gui::Adder(1.5);
    addaddr->setCenterPosition(12, 8)
        .addConnection(cgnd, "", gui::ConnectionDirection::In, gui::ConnectionSide::Left)
        .addConnection(cgnd, "", gui::ConnectionDirection::In, gui::ConnectionSide::Right)
        .addConnection(cgnd, "", gui::ConnectionDirection::Out, gui::ConnectionSide::Bottom);

    auto addaddroff = new gui::Adder(1.5);
    addaddroff->setCenterPosition(22, 4)
        .addConnection(cgnd, "", gui::ConnectionDirection::In, gui::ConnectionSide::Left)
        .addConnection(cgnd, "", gui::ConnectionDirection::In, gui::ConnectionSide::Right)
        .addConnection(cgnd, "", gui::ConnectionDirection::Out, gui::ConnectionSide::Bottom);

    auto alu = new gui::Alu("ALU", 8, 3);
    alu->setCenterPosition(49, 4)
        .addConnection(cmuxcin, "cin", gui::ConnectionDirection::In, gui::ConnectionSide::Left, 1)
        .addConnection(cgnd, "cout", gui::ConnectionDirection::Out, gui::ConnectionSide::Right, 1)
        .addConnection(cgnd, "func", gui::ConnectionDirection::In, gui::ConnectionSide::Right, 0)
        .addConnection(cgnd, "A", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom, 0)
        .addConnection(cgnd, "B", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom, 2)
        .addConnection(cgnd, "C", gui::ConnectionDirection::Out, gui::ConnectionSide::Top);




    auto ox = 70;
    auto oy = 20;
    auto and1 = new gui::And();
    and1->setOrientation(gui::Orientation::Down)
        .setCenterPosition(ox, oy)
        .addConnection(cgnd, "", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "", gui::ConnectionDirection::Out, gui::ConnectionSide::Top);
    auto and2 = new gui::And();
    and2->setOrientation(gui::Orientation::Down)
        .setTopLeftPosition(and1->getTopRight(0.5, 0))
        .addConnection(cgnd, "", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "", gui::ConnectionDirection::Out, gui::ConnectionSide::Top);
    auto and3 = new gui::And();
    and3->setOrientation(gui::Orientation::Down)
        .setTopLeftPosition(and2->getTopRight(0.5, 0))
        .addConnection(cgnd, "", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "", gui::ConnectionDirection::Out, gui::ConnectionSide::Top);
    auto xor1 = new gui::Xor();
    xor1->setOrientation(gui::Orientation::Right)
        .setTopLeftPosition(and3->getBottomRight(1, 2))
        .addConnection(cgnd, "", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "", gui::ConnectionDirection::Out, gui::ConnectionSide::Top);
    auto xor2 = new gui::Xor();
    xor2->setOrientation(gui::Orientation::Right)
        .setTopLeftPosition(xor1->getBottomLeft(0, 0.5))
        .addConnection(cgnd, "", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "", gui::ConnectionDirection::Out, gui::ConnectionSide::Top);
    auto xor3 = new gui::Xor();
    xor3->setOrientation(gui::Orientation::Right)
        .setTopLeftPosition(xor2->getBottomLeft(0, 0.5))
        .addConnection(cgnd, "", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "", gui::ConnectionDirection::Out, gui::ConnectionSide::Top);
    auto or1 = new gui::Or();
    or1->setOrientation(gui::Orientation::Up)
        .setBottomLeftPosition(xor1->getTopRight(1, -1))
        .addConnection(cgnd, "", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "", gui::ConnectionDirection::Out, gui::ConnectionSide::Top);
    auto muxaddrstore = new gui::Mux(2.5, 1);
    muxaddrstore->setBottomLeftPosition(or1->getTopRight(-1, -4))
        .addConnection(cgnd, "", gui::ConnectionDirection::In, gui::ConnectionSide::Left)
        .addConnection(cgnd, "0", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "1", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom);
    auto memaddrstore = new gui::Block(6, 2);
    memaddrstore->setCenterPosition(muxaddrstore->getTopCenter(0, -5))
        .configureSide(gui::ConnectionSide::Top, { 1,1 })
        .addConnection(cgnd, "entry", gui::ConnectionDirection::In, gui::ConnectionSide::Bottom)
        .addConnection(cgnd, "A0:5", gui::ConnectionDirection::Out, gui::ConnectionSide::Top, 0)
        .addConnection(cgnd, "A6:15", gui::ConnectionDirection::Out, gui::ConnectionSide::Top, 1);

    std::vector<gui::UIElement*> elements{
        latchpc,
        latchsp, latcht1, latcht2h, latcht2l, latchx, latchy, latcha,
        addaddr, addaddroff, muxnextadd, muxalua,muxcin,muxt2h,muxt2l,muxseladdr,muxseladdroff,alu,
        and1, and2,and3,xor1,xor2,xor3,or1,muxaddrstore,memaddrstore
    };
    for (auto item : elements)
    {
        _scene.addItem(item);
    }
}

void MainWindow::addTestElements()
{
    auto cgnd = gui::UIConnection::create(gui::ConnectionType::Wire, "GND");

    auto x1 = new gui::Mux("AAAA", 8, 5);
    x1->configureSide(gui::ConnectionSide::Top, { 1,1 })
        .configureSide(gui::ConnectionSide::Bottom, { 1,1 })
        .configureSide(gui::ConnectionSide::Left, { 1,1 })
        .configureSide(gui::ConnectionSide::Right, { 1,1 })
        .setOrientation(gui::Orientation::Up)
        .setCenterPosition(8, 8)
        .addConnection(cgnd, "a0:7", gui::ConnectionDirection::Out, gui::ConnectionFlags::Inverted, gui::ConnectionSide::Top, 0)
        .addConnection(cgnd, "a8:15", gui::ConnectionDirection::Out, gui::ConnectionSide::Top, 1)
        .addConnection(cgnd, "b0:7", gui::ConnectionDirection::Out, gui::ConnectionFlags::Inverted, gui::ConnectionSide::Right, 0)
        .addConnection(cgnd, "b8:15", gui::ConnectionDirection::Out, gui::ConnectionSide::Right, 1)
        .addConnection(cgnd, "c0:7", gui::ConnectionDirection::Out, gui::ConnectionFlags::Inverted, gui::ConnectionSide::Bottom, 0)
        .addConnection(cgnd, "c8:15", gui::ConnectionDirection::Out, gui::ConnectionSide::Bottom, 1)
        .addConnection(cgnd, "d0:7", gui::ConnectionDirection::Out, gui::ConnectionFlags::Inverted, gui::ConnectionSide::Left, 0)
        .addConnection(cgnd, "d8:15", gui::ConnectionDirection::Out, gui::ConnectionSide::Left, 1);

    auto x2 = new gui::Mux("Bbbb", 8, 5);
    x2->configureSide(gui::ConnectionSide::Top, { 1,1 })
        .configureSide(gui::ConnectionSide::Bottom, { 1,1 })
        .configureSide(gui::ConnectionSide::Left, { 1,1 })
        .configureSide(gui::ConnectionSide::Right, { 1,1 })
        .setOrientation(gui::Orientation::Right)
        .setCenterPosition(20, 8)
        .addConnection(cgnd, "a0:7", gui::ConnectionDirection::Out, gui::ConnectionFlags::Inverted, gui::ConnectionSide::Top, 0)
        .addConnection(cgnd, "a8:15", gui::ConnectionDirection::Out, gui::ConnectionSide::Top, 1)
        .addConnection(cgnd, "b0:7", gui::ConnectionDirection::Out, gui::ConnectionFlags::Inverted, gui::ConnectionSide::Right, 0)
        .addConnection(cgnd, "b8:15", gui::ConnectionDirection::Out, gui::ConnectionSide::Right, 1)
        .addConnection(cgnd, "c0:7", gui::ConnectionDirection::Out, gui::ConnectionFlags::Inverted, gui::ConnectionSide::Bottom, 0)
        .addConnection(cgnd, "c8:15", gui::ConnectionDirection::Out, gui::ConnectionSide::Bottom, 1)
        .addConnection(cgnd, "d0:7", gui::ConnectionDirection::Out, gui::ConnectionFlags::Inverted, gui::ConnectionSide::Left, 0)
        .addConnection(cgnd, "d8:15", gui::ConnectionDirection::Out, gui::ConnectionSide::Left, 1);

    auto x3 = new gui::Mux("CCccc", 8, 5);
    x3->configureSide(gui::ConnectionSide::Top, { 1,1 })
        .configureSide(gui::ConnectionSide::Bottom, { 1,1 })
        .configureSide(gui::ConnectionSide::Left, { 1,1 })
        .configureSide(gui::ConnectionSide::Right, { 1,1 })
        .setOrientation(gui::Orientation::Down)
        .setCenterPosition(8, 20)
        .addConnection(cgnd, "a0:7", gui::ConnectionDirection::Out, gui::ConnectionFlags::Inverted, gui::ConnectionSide::Top, 0)
        .addConnection(cgnd, "a8:15", gui::ConnectionDirection::Out, gui::ConnectionSide::Top, 1)
        .addConnection(cgnd, "b0:7", gui::ConnectionDirection::Out, gui::ConnectionFlags::Inverted, gui::ConnectionSide::Right, 0)
        .addConnection(cgnd, "b8:15", gui::ConnectionDirection::Out, gui::ConnectionSide::Right, 1)
        .addConnection(cgnd, "c0:7", gui::ConnectionDirection::Out, gui::ConnectionFlags::Inverted, gui::ConnectionSide::Bottom, 0)
        .addConnection(cgnd, "c8:15", gui::ConnectionDirection::Out, gui::ConnectionSide::Bottom, 1)
        .addConnection(cgnd, "d0:7", gui::ConnectionDirection::Out, gui::ConnectionFlags::Inverted, gui::ConnectionSide::Left, 0)
        .addConnection(cgnd, "d8:15", gui::ConnectionDirection::Out, gui::ConnectionSide::Left, 1);

    auto x4 = new gui::Mux("DDDDDD", 8, 5);
    x4->configureSide(gui::ConnectionSide::Top, { 1,1 })
        .configureSide(gui::ConnectionSide::Bottom, { 1,1 })
        .configureSide(gui::ConnectionSide::Left, { 1,1 })
        .configureSide(gui::ConnectionSide::Right, { 1,1 })
        .setOrientation(gui::Orientation::Left)
        .setCenterPosition(20, 20)
        .addConnection(cgnd, "a0:7", gui::ConnectionDirection::Out, gui::ConnectionFlags::Inverted, gui::ConnectionSide::Top, 0)
        .addConnection(cgnd, "a8:15", gui::ConnectionDirection::Out, gui::ConnectionSide::Top, 1)
        .addConnection(cgnd, "b0:7", gui::ConnectionDirection::Out, gui::ConnectionFlags::Inverted, gui::ConnectionSide::Right, 0)
        .addConnection(cgnd, "b8:15", gui::ConnectionDirection::Out, gui::ConnectionSide::Right, 1)
        .addConnection(cgnd, "c0:7", gui::ConnectionDirection::Out, gui::ConnectionFlags::Inverted, gui::ConnectionSide::Bottom, 0)
        .addConnection(cgnd, "c8:15", gui::ConnectionDirection::Out, gui::ConnectionSide::Bottom, 1)
        .addConnection(cgnd, "d0:7", gui::ConnectionDirection::Out, gui::ConnectionFlags::Inverted, gui::ConnectionSide::Left, 0)
        .addConnection(cgnd, "d8:15", gui::ConnectionDirection::Out, gui::ConnectionSide::Left, 1);

    std::vector<gui::UIElement*> elements{
        x1,x2,x3,x4
    };

    for (auto item : elements)
    {
        _scene.addItem(item);
    }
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

 