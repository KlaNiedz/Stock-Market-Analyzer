#include "MainWindow.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), m_label("Hello World") {
    setWindowTitle("Stock Market Analyzer");
    resize(800, 600);
    m_label.setAlignment(Qt::AlignCenter);
    setCentralWidget(&m_label);
}