
#ifndef _MAINWINDOW_H
#define _MAINWINDOW_H

#include <vector>
#include <QMainWindow>
#include <QCloseEvent>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow();

signals:
    /** @brief signal sent when window is about to terminate */
    void terminating();

private:
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void closeEvent(QCloseEvent* event) override;
};

#endif
