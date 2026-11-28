#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QVBoxLayout>
#include <QLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    auto *central = new QWidget(this);
    auto *layout = new QVBoxLayout(central);

    auto *inputEditor = new QPlainTextEdit(this);
    inputEditor->setPlaceholderText("Enter text");
    inputEditor->setLineWrapMode(QPlainTextEdit::WidgetWidth);

    auto *outputView = new QPlainTextEdit(this);
    outputView->setReadOnly(true);
    outputView->setPlaceholderText("Result will be shown here");

    layout->addWidget(inputEditor);
    layout->addWidget(outputView);

    setCentralWidget(central);
}

MainWindow::~MainWindow()
{
    delete ui;
}
