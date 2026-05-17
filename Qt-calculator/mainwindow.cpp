#include "mainwindow.h"
#include <QLabel>
#include <QVBoxLayout>
#include <QDateTime>
#include <QFile>
#include <QTextStream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout *mainLayout = new QVBoxLayout(central);

    // ВВОД
    QHBoxLayout *inputLayout = new QHBoxLayout();

    aEdit = new QLineEdit();
    aEdit->setPlaceholderText("Введите число");

    opBox = new QComboBox();
    opBox->addItems({"+", "-", "*", "/"});

    bEdit = new QLineEdit();
    bEdit->setPlaceholderText("Введите число");

    inputLayout->addWidget(aEdit);
    inputLayout->addWidget(opBox);
    inputLayout->addWidget(bEdit);

    // КНОПКИ
    QHBoxLayout *btnLayout = new QHBoxLayout();

    calcBtn = new QPushButton("CALCULATE");
    exportBtn = new QPushButton("EXPORT");

    QPushButton *clearBtn = new QPushButton("CLEAR");

    btnLayout->addWidget(calcBtn);
    btnLayout->addWidget(exportBtn);
    btnLayout->addWidget(clearBtn);

    // ИСТОРИЯ
    output = new QTextBrowser();

    // СБОРКА
    mainLayout->addLayout(inputLayout);
    mainLayout->addLayout(btnLayout);
    mainLayout->addWidget(output);

    // СИГНАЛЫ
    connect(calcBtn, &QPushButton::clicked, this, &MainWindow::onCalc);
    connect(exportBtn, &QPushButton::clicked, this, &MainWindow::onExport);

    connect(clearBtn, &QPushButton::clicked, [this]() {
        output->clear();
    });

    // СТИЛЬ
    setStyleSheet(R"(
        QWidget {
            background-color: #121212;
            color: white;
            font-size: 14px;
        }

        QLineEdit, QComboBox {
            background-color: #1e1e1e;
            border: 1px solid #333;
            padding: 6px;
            border-radius: 5px;
        }

        QTextBrowser {
            background-color: #0d0d0d;
            border: 1px solid #333;
        }

        QPushButton {
            background-color: #2b2b2b;
            padding: 7px;
            border-radius: 6px;
        }

        QPushButton:hover {
            background-color: #3a3a3a;
        }
    )");
}

double MainWindow::calc(double a, double b, QString op)
{
    if (op == "+") return a + b;
    if (op == "-") return a - b;
    if (op == "*") return a * b;
    if (op == "/") {
        if (b == 0) return 0;
        return a / b;
    }
    return 0;
}

void MainWindow::onCalc()
{
    double a = aEdit->text().toDouble();
    double b = bEdit->text().toDouble();
    QString op = opBox->currentText();

    double res = calc(a, b, op);

    QString line = QString("%1 %2 %3 = %4")
                   .arg(a, 0, 'g', 10)
                   .arg(op)
                   .arg(b, 0, 'g', 10)
                   .arg(res, 0, 'g', 10);

    QString time = QDateTime::currentDateTime()
                   .toString("hh:mm:ss dd.MM.yyyy");

    output->append("[" + time + "] " + line);

    log("CALC: " + line);
}

void MainWindow::onExport()
{
    QFile file("export.txt");

    if (file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QTextStream out(&file);
        out << output->toPlainText();
        file.close();
    }

    log("EXPORT");
}

void MainWindow::log(QString text)
{
    QFile file("log.txt");

    if (file.open(QIODevice::Append | QIODevice::Text))
    {
        QTextStream out(&file);

        QString time = QDateTime::currentDateTime()
                       .toString("[hh:mm:dd-MM-yyyy]");

        out << time << " " << text << "\n";

        file.close();
    }
}
