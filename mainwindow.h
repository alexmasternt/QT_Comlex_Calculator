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
#include <Qlabel>
#include <QTableWidget>
#include <QDockWidget>
#include <QVBoxLayout>
#include "expressionparser.h"
#include "complexnumber.h"
#include <optional>  // для std::optional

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
    void onFunctionClicked();///< conj, arg, abs
    void onDeleteClicked();


    void updateResultForm(); ///< Переключение формы результата


    void on_pushButton_Theme_clicked();

private:
    Ui::MainWindow *ui;

    bool isDarkTheme = true;

    void loadTheme(const QString &themeName);

    ExpressionParser parser; ///< Парсер выражений

    void connectSignals(); ///< Соединение сигналов и слотов

    // Хранит последний вычисленный результат
    std::optional<ComplexNumber> lastResult;

    // Инициализация таблицы истории
    void initHistoryDock();

    // Добавление записи в историю
    void addHistoryRecord(const QString &expression, const QString &result);

    QDockWidget *dockHistory = nullptr;
    QTableWidget *tableHistory = nullptr;
    QLabel *emptyHistoryLabel = nullptr;
    QPushButton *clearHistoryButton = nullptr;
    QVBoxLayout *dockLayout = nullptr;

    void copyResultToClipboard();
    void insertExampleFromClipboard();

    QString normalizeExpression(const QString &expr);


protected:
    bool eventFilter(QObject *obj, QEvent *event) override;
};

#endif // MAINWINDOW_H
