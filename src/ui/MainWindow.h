#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QMainWindow>
#include <QLabel>

class MainWindow : public QMainWindow{
    Q_OBJECT
    QLabel m_label;
public:
    explicit MainWindow(QWidget *parent = nullptr);
};
#endif