/*
 * mainwindow.cpp
 *
 * Реализация основного окна калькулятора комплексных чисел.
 * Поддерживает ввод выражений, вычисление результата и очистку.
 */

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "expressionparser.h" // на случай, если нужен тип
#include "complexnumber.h"    // тоже на случай
#include <QMessageBox>
#include <QDebug>
#include <cmath> // для std::isnan

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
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
    // Цифры и "i"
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
    connect(ui->pushButton_i, &QPushButton::clicked, this, &MainWindow::onDigitClicked);

    // Операторы
    connect(ui->pushButton_Plus, &QPushButton::clicked, this, &MainWindow::onOperatorClicked);
    connect(ui->pushButton_Minus, &QPushButton::clicked, this, &MainWindow::onOperatorClicked);
    connect(ui->pushButton_Multiplication, &QPushButton::clicked, this, &MainWindow::onOperatorClicked);
    connect(ui->pushButton_Division, &QPushButton::clicked, this, &MainWindow::onOperatorClicked);
    connect(ui->pushButton_Power, &QPushButton::clicked, this, &MainWindow::onOperatorClicked);
    connect(ui->pushButton_leftBracket, &QPushButton::clicked, this, &MainWindow::onOperatorClicked);
    connect(ui->pushButton_rightBracket, &QPushButton::clicked, this, &MainWindow::onOperatorClicked);

    // Функции
    connect(ui->pushButton_Modulus, &QPushButton::clicked, this, &MainWindow::onFunctionClicked);
    connect(ui->pushButton_Conjugate, &QPushButton::clicked, this, &MainWindow::onFunctionClicked);
    connect(ui->pushButton_Argument, &QPushButton::clicked, this, &MainWindow::onFunctionClicked);

    // Дополнительно
    connect(ui->pushButton_decimal, &QPushButton::clicked, this, &MainWindow::onDecimalClicked);
    connect(ui->pushButton_PlusMinus, &QPushButton::clicked, this, &MainWindow::onPlusMinusClicked);

    // Очистка и вычисление
    connect(ui->pushButton_AC, &QPushButton::clicked, this, &MainWindow::onClearClicked);
    connect(ui->btn_calculate, &QPushButton::clicked, this, &MainWindow::onCalculateClicked);

    connect(ui->comboBox_form, QOverload<int>::of(&QComboBox::currentIndexChanged),
        this, &MainWindow::updateResultForm);

}

// ------------------ Слоты ------------------

void MainWindow::onDigitClicked()
{
    QPushButton *button = qobject_cast<QPushButton *>(sender());
    if (!button)
        return;
    ui->expressionLine->insert(button->text());
}

void MainWindow::onOperatorClicked()
{
    QPushButton *button = qobject_cast<QPushButton *>(sender());
    if (!button)
        return;
    ui->expressionLine->insert(button->text());
}

void MainWindow::onFunctionClicked()
{
    QPushButton *button = qobject_cast<QPushButton *>(sender()); //
    if (!button)
        return;

    QString func = button->text(); // "conj", "arg", "|z|"

    // Преобразуем текст кнопки в стандартное имя функции для парсера
    if (func == "|z|")
        func = "abs";
    else
        func = func.toLower();
    ui->expressionLine->insert(func + "(");
}

void MainWindow::onDecimalClicked()
{
    ui->expressionLine->insert(".");
}

void MainWindow::onPlusMinusClicked()
{
    QString text = ui->expressionLine->text();
    if (text.isEmpty())
    {
        ui->expressionLine->setText("-");
        return;
    }

    // Меняем знак последнего числа
    int i = text.length() - 1;
    while (i >= 0 && (text[i].isDigit() || text[i] == '.'))
        i--;

    if (i >= 0 && text[i] == '-')
        text.remove(i, 1);
    else
        text.insert(i + 1, "-");

    ui->expressionLine->setText(text);
}

void MainWindow::onClearClicked()
{
    ui->expressionLine->clear();
    ui->resultLine->clear();
}

void MainWindow::updateResultForm()
{
    if (!lastResult.has_value()) // проверка, что результат уже есть
        return;

    QString output;
    QString form = ui->comboBox_form->currentText();

    if (form == "Алгебраическая")
        output = lastResult->toAlgebraic();
    else if (form == "Тригонометрическая")
        output = lastResult->toTrigonometric();
    else if (form == "Показательная")
        output = lastResult->toExponential();

    ui->resultLine->setText(output);
}


void MainWindow::onCalculateClicked()
{
    QString expression = ui->expressionLine->text();
    qDebug() << "[DEBUG] Input expression:" << expression;

    try
    {
        // --- 1) Вычисляем результат через ExpressionParser
        ComplexNumber result = parser.evaluate(expression);

        // --- 2) Проверка на NaN
        if (std::isnan(result.real) || std::isnan(result.imag))
        {
            ui->resultLine->setText("Ошибка в выражении");
            qDebug() << "[DEBUG] Result is NaN";
            lastResult.reset(); // очищаем прошлый результат
            return;
        }

        // --- 3) Сохраняем результат для последующего обновления формы
        lastResult = result;

        // --- 4) Обновляем отображение в выбранной форме
        updateResultForm();

        // --- 5) Отладка
        qDebug() << "[DEBUG] Parsed result real =" << result.real << " imag =" << result.imag;
        qDebug() << "[DEBUG] Displayed output =" << ui->resultLine->text();
    }
    catch (const std::exception &ex)
    {
        QMessageBox::warning(this, "Ошибка", ex.what());
        qDebug() << "[DEBUG] Exception:" << ex.what();
        lastResult.reset(); // очищаем прошлый результат
    }
}
