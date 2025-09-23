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
#include <QLabel>
#include <QTableWidget>
#include <QDockWidget>
#include <QVBoxLayout>
#include "expressionparser.h"
#include "complexnumber.h"
#include <optional> // для std::optional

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
    explicit MainWindow(QWidget *parent = nullptr); // Конструктор главного окна
    ~MainWindow();                                  // Деструктор главного окна

private slots:
    void onDigitClicked();     // Обработка нажатия цифровых кнопок (0–9, i)
    void onOperatorClicked();  // Обработка нажатия операторов (+, -, *, /, ^, скобки)
    void onDecimalClicked();   // Обработка нажатия кнопки десятичной точки
    void onPlusMinusClicked(); // Обработка нажатия кнопки смены знака
    void onClearClicked();     // Обработка нажатия кнопки очистки (AC)
    void onCalculateClicked(); // Обработка нажатия кнопки вычисления (=)
    void onFunctionClicked();  // Обработка нажатия кнопок функций (conj, arg, abs)
    void onDeleteClicked();    // Обработка нажатия кнопки удаления символа

    void updateResultForm(); // Переключение формы отображения результата

    void on_pushButton_Theme_clicked(); // Обработка нажатия кнопки смены темы

private:
    Ui::MainWindow *ui; // Указатель на UI

    bool isDarkTheme = true; // Флаг текущей темы оформления

    void loadTheme(const QString &themeName); // Загрузка темы оформления

    ExpressionParser parser; // Парсер выражений

    void connectSignals(); // Подключение сигналов к слотам

    std::optional<ComplexNumber> lastResult; // Хранит последний вычисленный результат

    void initHistoryDock(); // Инициализация док-виджета истории

    void addHistoryRecord(const QString &expression, const QString &result); // Добавление записи в историю

    QDockWidget *dockHistory = nullptr;        // Док-виджет истории
    QTableWidget *tableHistory = nullptr;      // Таблица истории
    QLabel *emptyHistoryLabel = nullptr;       // Надпись для пустой истории
    QPushButton *clearHistoryButton = nullptr; // Кнопка очистки истории
    QVBoxLayout *dockLayout = nullptr;         // Layout для док-виджета

    void copyResultToClipboard();      // Копирование результата в буфер обмена
    void insertExampleFromClipboard(); // Вставка выражения из буфера обмена

    QString normalizeExpression(const QString &expr); // Нормализация выражения

protected:
    bool eventFilter(QObject *obj, QEvent *event) override; // Фильтр событий для скрытия истории
};

#endif // MAINWINDOW_H
