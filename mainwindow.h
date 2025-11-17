#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QRegularExpression>
#include <QStringListModel>
#include <QTimer>
#include "endscreen.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr, QString str = "");
    ~MainWindow();


private slots:
    void updateCountdown();

private:
    Ui::MainWindow *ui;
    void processText(const QString &text);
    QStringListModel* model1 = new QStringListModel(this);
    QStringListModel* model2 = new QStringListModel(this);
    QTimer *countdownTimer;
    QString str;
    int percentage;
};
#endif // MAINWINDOW_H
