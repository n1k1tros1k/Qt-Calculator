#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QTextBrowser>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);

private slots:
    void onCalc();
    void onExport();

private:
    QLineEdit *aEdit;
    QLineEdit *bEdit;
    QComboBox *opBox;
    QPushButton *calcBtn;
    QPushButton *exportBtn;
    QTextBrowser *output;

    double calc(double a, double b, QString op);
    void log(QString text);
};

#endif
