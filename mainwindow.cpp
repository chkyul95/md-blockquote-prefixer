#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QVBoxLayout>
#include <QClipboard>
#include <QGuiApplication>
#include <QFont>
#include <QLayout>
#include <QString>
#include <QStringView>

QString prependToEachLine(const QString& input, const QString& prefix) {
    QStringView view(input);
    while (!view.isEmpty() && (view.back() == QLatin1Char('\n') || view.back() == QLatin1Char('\r'))) {
        view.chop(1);
    }

    if (view.isEmpty()) {
        return {};
    }

    QString out;

    qsizetype start = 0;
    while (start <= view.size()) {
        qsizetype nlPos = view.indexOf(QLatin1Char('\n'), start);
        qsizetype end = (nlPos == -1) ? view.size() : nlPos;

        qsizetype contentEnd = end;
        if (contentEnd > start && view.at(contentEnd - 1) == QLatin1Char('\r')) {
            --contentEnd;
        }

        out += prefix;

        if (contentEnd > start) {
            out += QLatin1Char(' ');
        }

        out += view.mid(start, contentEnd - start);

        if (nlPos == -1) {
            break;
        }
        out += QLatin1Char('\n');
        start = nlPos + 1;
    }

    return out;
}

void MainWindow::onPrefix() {
    const QString inText =inputEditor->toPlainText();
    if (inText.isEmpty()) {
        outputView->clear();
        return;
    }

    outputView->setPlainText(prependToEachLine(inText, ">"));
}

void MainWindow::onCopyClicked() {
    QClipboard *clipboard = QGuiApplication::clipboard();
    clipboard->setText(outputView->toPlainText(), QClipboard::Clipboard);
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    auto *central = new QWidget(this);
    auto *layout = new QVBoxLayout(central);

    titleLabel = new QLabel("MD Blockquote Prefixer", this);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(18);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);

    inputEditor = new QPlainTextEdit(this);
    inputEditor->setPlaceholderText("Enter text");
    inputEditor->setLineWrapMode(QPlainTextEdit::WidgetWidth);

    outputView = new QPlainTextEdit(this);
    outputView->setReadOnly(true);
    outputView->setPlaceholderText("Result will be shown here");

    copyBtn = new QPushButton("Copy", this);

    layout->addWidget(titleLabel);
    layout->addWidget(inputEditor);
    layout->addWidget(outputView);
    layout->addWidget(copyBtn);

    setCentralWidget(central);

    connect(inputEditor, &QPlainTextEdit::textChanged, this, &MainWindow::onPrefix);
    connect(copyBtn, &QPushButton::clicked, this, &MainWindow::onCopyClicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}
