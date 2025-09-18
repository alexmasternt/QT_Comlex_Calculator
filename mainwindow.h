/*
 * mainwindow.h
 *
 * Основное окно калькулятора комплексных чисел.
 * Реализует связь интерфейса с ExpressionParser и ComplexNumber.
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include "expressionparser.h"
#include "complexnumber.h"

QT_BEGIN_NAMESPACE
namespace Ui
{
    class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onDigitClicked();     ///< Цифры 0–9
    void onOperatorClicked();  ///< + - * /
    void onDecimalClicked();   ///< .
    void onPlusMinusClicked(); ///< ±
    void onClearClicked();     ///< AC
    void onCalculateClicked(); ///< =
    void onFunctionClicked();

    void updateResultForm();


private:
    Ui::MainWindow *ui;
    ExpressionParser parser; ///< Парсер выражений

    void connectSignals(); ///< Соединение сигналов и слотов

        // Хранит последний вычисленный результат
    std::optional<ComplexNumber> lastResult;
};

#endif // MAINWINDOW_H
