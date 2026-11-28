#ifndef MAINWINDOW_H
#define MAINWINDOW_H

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
    void onPrefixClicked();

private:
    Ui::MainWindow *ui;

    QPlainTextEdit *inputEditor;
    QPlainTextEdit *outputView;

    QPushButton *prefixBtn;
};
#endif // MAINWINDOW_H
