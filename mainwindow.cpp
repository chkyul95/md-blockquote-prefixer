#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QVBoxLayout>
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

void MainWindow::onPrefixClicked() {
    const QString inText =inputEditor->toPlainText();
    if (inText.isEmpty()) {
        outputView->clear();
        return;
    }

    outputView->setPlainText(prependToEachLine(inText, ">"));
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

    prefixBtn = new QPushButton("Prefix", this);

    layout->addWidget(titleLabel);
    layout->addWidget(inputEditor);
    layout->addWidget(prefixBtn);
    layout->addWidget(outputView);

    setCentralWidget(central);

    connect(prefixBtn, &QPushButton::clicked, this, &MainWindow::onPrefixClicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}
