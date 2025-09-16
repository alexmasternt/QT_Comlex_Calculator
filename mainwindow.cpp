/*
 * mainwindow.cpp
 *
 * Реализация основного окна калькулятора комплексных чисел.
 * Поддерживает ввод выражений, вычисление результата и очистку.
 */

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connectSignals();

    // resultLine только для отображения
    ui->resultLine->setReadOnly(true);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::connectSignals()
{
    // Цифры
    connect(ui->pushButton_0, &QPushButton::clicked, this, &MainWindow::onDigitClicked);
    connect(ui->pushButton_1, &QPushButton::clicked, this, &MainWindow::onDigitClicked);
    connect(ui->pushButton_2, &QPushButton::clicked, this, &MainWindow::onDigitClicked);
    connect(ui->pushButton_3, &QPushButton::clicked, this, &MainWindow::onDigitClicked);
    connect(ui->pushButton_4, &QPushButton::clicked, this, &MainWindow::onDigitClicked);
    connect(ui->pushButton_5, &QPushButton::clicked, this, &MainWindow::onDigitClicked);
    connect(ui->pushButton_6, &QPushButton::clicked, this, &MainWindow::onDigitClicked);
    connect(ui->pushButton_7, &QPushButton::clicked, this, &MainWindow::onDigitClicked);
    connect(ui->pushButton_8, &QPushButton::clicked, this, &MainWindow::onDigitClicked);
    connect(ui->pushButton_9, &QPushButton::clicked, this, &MainWindow::onDigitClicked);

    // Операторы
    connect(ui->pushButton_Plus, &QPushButton::clicked, this, &MainWindow::onOperatorClicked);
    connect(ui->pushButton_Minus, &QPushButton::clicked, this, &MainWindow::onOperatorClicked);
    connect(ui->pushButton_Multiplication, &QPushButton::clicked, this, &MainWindow::onOperatorClicked);
    connect(ui->pushButton_Division, &QPushButton::clicked, this, &MainWindow::onOperatorClicked);

    // Дополнительно
    connect(ui->pushButton_decimal, &QPushButton::clicked, this, &MainWindow::onDecimalClicked);
    connect(ui->pushButton_PlusMinus, &QPushButton::clicked, this, &MainWindow::onPlusMinusClicked);

    // Очистка и вычисление
    connect(ui->pushButton_AC, &QPushButton::clicked, this, &MainWindow::onClearClicked);
    connect(ui->btn_calculate, &QPushButton::clicked, this, &MainWindow::onCalculateClicked);
}

// ------------------ Слоты ------------------

void MainWindow::onDigitClicked()
{
    QPushButton *button = qobject_cast<QPushButton*>(sender());
    if (!button) return;
    ui->expressionLine->insert(button->text());
}

void MainWindow::onOperatorClicked()
{
    QPushButton *button = qobject_cast<QPushButton*>(sender());
    if (!button) return;
    ui->expressionLine->insert(button->text());
}

void MainWindow::onDecimalClicked()
{
    ui->expressionLine->insert(".");
}

void MainWindow::onPlusMinusClicked()
{
    QString text = ui->expressionLine->text();
    if (text.isEmpty()) {
        ui->expressionLine->setText("-");
        return;
    }

    // Меняем знак последнего числа
    int i = text.length() - 1;
    while (i >= 0 && (text[i].isDigit() || text[i] == '.')) i--;

    if (i >= 0 && text[i] == '-') text.remove(i, 1);
    else text.insert(i + 1, "-");

    ui->expressionLine->setText(text);
}

void MainWindow::onClearClicked()
{
    ui->expressionLine->clear();
    ui->resultLine->clear();
}

void MainWindow::onCalculateClicked()
{
    QString expression = ui->expressionLine->text();

    try {
        ComplexNumber result = parser.evaluate(expression); // 🔹 передаем QString напрямую
        ui->resultLine->setText(result.toString()); // теперь ответ в отдельном поле

    }
    catch (const std::exception &ex) {
        QMessageBox::warning(this, "Ошибка", ex.what());
    }
}

