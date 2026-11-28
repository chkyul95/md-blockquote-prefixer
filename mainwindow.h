#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QLabel>
#include <QMainWindow>
#include <QPlainTextEdit>
#include <QPushButton>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onPrefix();
    void onCopyClicked();

private:
    Ui::MainWindow *ui;

    QLabel *titleLabel;

    QPlainTextEdit *inputEditor;
    QPlainTextEdit *outputView;

    QPushButton *copyBtn;
};
#endif // MAINWINDOW_H
