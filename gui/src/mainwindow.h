
#ifndef _MAINWINDOW_H
#define _MAINWINDOW_H

#include <vector>
#include <QMainWindow>
#include <QCloseEvent>
#include <QGraphicsView>

#include "uielement.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

private:
    std::shared_ptr<QGraphicsView> _graphicsview;
    QGraphicsScene _scene;

public:
    MainWindow(int width, int height);

signals:
    /** @brief signal sent when window is about to terminate */
    void terminating();

private:
    void addTestElements();
    void addElements();
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void closeEvent(QCloseEvent* event) override;
};

#endif
