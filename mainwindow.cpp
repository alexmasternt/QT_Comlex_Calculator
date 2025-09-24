/*
 * mainwindow.cpp
 *
 * Реализация основного окна калькулятора комплексных чисел.
 * Поддерживает ввод выражений, вычисление результата и очистку.
 */

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "expressionparser.h"
#include "complexnumber.h"
#include <QMessageBox>
#include <QDebug>
#include <cmath>
#include <QFile>
#include <QClipboard>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLineEdit>

// Конструктор главного окна
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this); // Инициализация UI
    connectSignals();  // Подключение сигналов к слотам
    initHistoryDock(); // Инициализация док-виджета истории

    ui->resultLine->setReadOnly(true);   // Строка результата только для чтения
    loadTheme("dark");                   // Загружаем темную тему по умолчанию
    ui->pushButton_Theme->setText("☀️"); // Иконка темы

    connect(ui->expressionLine, &QLineEdit::returnPressed,
        this, &MainWindow::onCalculateClicked);


    // Автоматическая нормализация выражения при изменении текста
    connect(ui->expressionLine, &QLineEdit::textChanged, this, [this](const QString &text)
            {
        QString norm = normalizeExpression(text);
        if (norm != text) {
            int pos = ui->expressionLine->cursorPosition();
            ui->expressionLine->setText(norm);
            ui->expressionLine->setCursorPosition(pos);
        } });
}

// Деструктор главного окна
MainWindow::~MainWindow()
{
    delete ui;
}

// Подключение сигналов к соответствующим слотам
void MainWindow::connectSignals()
{
    // Сигналы для цифровых кнопок и "i"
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

    // Сигналы для операторов
    connect(ui->pushButton_Plus, &QPushButton::clicked, this, &MainWindow::onOperatorClicked);
    connect(ui->pushButton_Minus, &QPushButton::clicked, this, &MainWindow::onOperatorClicked);
    connect(ui->pushButton_Multiplication, &QPushButton::clicked, this, &MainWindow::onOperatorClicked);
    connect(ui->pushButton_Division, &QPushButton::clicked, this, &MainWindow::onOperatorClicked);
    connect(ui->pushButton_Power, &QPushButton::clicked, this, &MainWindow::onOperatorClicked);
    connect(ui->pushButton_leftBracket, &QPushButton::clicked, this, &MainWindow::onOperatorClicked);
    connect(ui->pushButton_rightBracket, &QPushButton::clicked, this, &MainWindow::onOperatorClicked);

    // Сигналы для функций
    connect(ui->pushButton_Modulus, &QPushButton::clicked, this, &MainWindow::onFunctionClicked);
    connect(ui->pushButton_Conjugate, &QPushButton::clicked, this, &MainWindow::onFunctionClicked);
    connect(ui->pushButton_Argument, &QPushButton::clicked, this, &MainWindow::onFunctionClicked);

    // Дополнительные сигналы
    connect(ui->pushButton_decimal, &QPushButton::clicked, this, &MainWindow::onDecimalClicked);
    connect(ui->pushButton_PlusMinus, &QPushButton::clicked, this, &MainWindow::onPlusMinusClicked);

    // Сигналы для очистки и вычисления
    connect(ui->pushButton_AC, &QPushButton::clicked, this, &MainWindow::onClearClicked);
    connect(ui->btn_calculate, &QPushButton::clicked, this, &MainWindow::onCalculateClicked);

    connect(ui->pushButton_Delete, &QPushButton::clicked, this, &MainWindow::onDeleteClicked);

    // Сигнал для смены формы результата
    connect(ui->comboBox_form, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::updateResultForm);

    // Сигнал для показа/скрытия истории
    connect(ui->pushButton_History, &QPushButton::clicked, this, [=]()
            {
        if(dockHistory) dockHistory->setVisible(!dockHistory->isVisible()); });

    // Сигналы для копирования и вставки
    connect(ui->pushButton_Copy, &QPushButton::clicked, this, &MainWindow::copyResultToClipboard);
    connect(ui->pushButton_Insert, &QPushButton::clicked, this, &MainWindow::insertExampleFromClipboard);
}

// Слот для обработки нажатия цифровых кнопок и "i"
void MainWindow::onDigitClicked()
{
    QPushButton *button = qobject_cast<QPushButton *>(sender()); // Получаем кнопку
    if (!button)
        return;
    ui->expressionLine->insert(button->text()); // Вставляем текст кнопки
}

// Слот для обработки нажатия операторов
void MainWindow::onOperatorClicked()
{
    QPushButton *button = qobject_cast<QPushButton *>(sender());
    if (!button)
        return;
    ui->expressionLine->insert(button->text()); // Вставляем оператор
}

// Слот для обработки нажатия кнопок функций
void MainWindow::onFunctionClicked()
{
    QPushButton *button = qobject_cast<QPushButton *>(sender());
    if (!button)
        return;

    QString func = button->text(); // Получаем текст кнопки

    // Преобразуем текст кнопки в стандартное имя функции для парсера
    if (func == "|z|")
        func = "abs";
    else if (func == "arg(z)")
        func = "arg";
    else if (func == "conj(z)")
        func = "conj";
    else
        func = func.toLower();
    ui->expressionLine->insert(func + "("); // Вставляем функцию
}

// Слот для обработки нажатия кнопки десятичной точки
void MainWindow::onDecimalClicked()
{
    ui->expressionLine->insert("."); // Вставляем точку
}

// Слот для обработки нажатия кнопки смены знака
void MainWindow::onPlusMinusClicked()
{
    QString text = ui->expressionLine->text();
    if (text.isEmpty())
    {
        ui->expressionLine->setText("-"); // Если строка пуста, просто вставляем минус
        return;
    }

    // Меняем знак последнего числа
    int i = text.length() - 1;
    while (i >= 0 && (text[i].isDigit() || text[i] == '.'))
        i--;

    if (i >= 0 && text[i] == '-')
        text.remove(i, 1); // Удаляем минус
    else
        text.insert(i + 1, "-"); // Вставляем минус

    ui->expressionLine->setText(text);
}

// Слот для очистки выражения и результата
void MainWindow::onClearClicked()
{
    ui->expressionLine->clear(); // Очищаем строку выражения
    ui->resultLine->clear();     // Очищаем строку результата
}

// Слот для удаления символа перед курсором
void MainWindow::onDeleteClicked()
{
    qDebug() << "Delete clicked";

    int cursorPos = ui->expressionLine->cursorPosition();
    QString text = ui->expressionLine->text();

    if (cursorPos > 0)
    {
        text.remove(cursorPos - 1, 1); // Удаляем символ перед курсором
        ui->expressionLine->setText(text);
        ui->expressionLine->setCursorPosition(cursorPos - 1); // Возвращаем курсор
    }
}

// Слот для обновления формы отображения результата
void MainWindow::updateResultForm()
{
    if (!lastResult.has_value())
        return;

    ui->resultLine->setFont(QFont("Segoe UI Semibold", 30));

    QString output;
    QString form = ui->comboBox_form->currentText(); // Получаем выбранную форму

    // Форматируем результат в выбранной форме
    if (form == "Алгебраическая")
        output = lastResult->toAlgebraic();
    else if (form == "Тригонометрическая")
        output = lastResult->toTrigonometric();
    else if (form == "Показательная")
        output = lastResult->toExponential();

    ui->resultLine->setText(output); // Отображаем результат

    // Автоматическая подгонка размера шрифта
    QFont font = ui->resultLine->font();
    int fontSize = font.pointSize();
    // int fontSize = 30;
    QFontMetrics fm(font);

    int textWidth = fm.horizontalAdvance(output);
    int availableWidth = ui->resultLine->width() - 6; // небольшой отступ

    while (textWidth > availableWidth && fontSize > 6)
    {
        fontSize--;
        font.setPointSize(fontSize);
        fm = QFontMetrics(font);
        textWidth = fm.horizontalAdvance(output);
    }

    // если текст влезает с запасом, возвращаем размер к 30
    if (textWidth < availableWidth * 0.7 && fontSize < 30)
    {
        fontSize = 30;
        font.setPointSize(fontSize);
        ui->resultLine->setFont(font);
    }

    ui->resultLine->setFont(font);
    // if (isDarkTheme)
    //     ui->resultLine->setStyleSheet("color: white;");
    // else
    //     ui->resultLine->setStyleSheet("color: black;");
}

// Слот для вычисления выражения
void MainWindow::onCalculateClicked()
{
    QString expression = ui->expressionLine->text();
    qDebug() << "[DEBUG] Input expression:" << expression;

    try
    {
        // Вычисляем результат через ExpressionParser
        ComplexNumber result = parser.evaluate(expression);

        // Проверка на NaN
        if (std::isnan(result.real) || std::isnan(result.imag))
        {
            ui->resultLine->setStyleSheet("color: red; font-size: 14px;");
            ui->resultLine->setText("Ошибка в выражении");
            qDebug() << "[DEBUG] Result is NaN";
            lastResult.reset(); // Очищаем прошлый результат
            return;
        }

        lastResult = result; // Сохраняем результат

        updateResultForm(); // Обновляем отображение

        // Отладочная информация
        qDebug() << "[DEBUG] Parsed result real =" << result.real << " imag =" << result.imag;
        qDebug() << "[DEBUG] Displayed output =" << ui->resultLine->text();
    }
    catch (const std::exception &ex)
    {
        QMessageBox::warning(this, "Ошибка", ex.what());
        qDebug() << "[DEBUG] Exception:" << ex.what();
        lastResult.reset(); // Очищаем прошлый результат
    }

    addHistoryRecord(expression, ui->resultLine->text()); // Добавляем в историю
}

// Инициализация док-виджета истории
void MainWindow::initHistoryDock()
{
    dockHistory = new QDockWidget("История", this);
    dockHistory->setFeatures(QDockWidget::NoDockWidgetFeatures);
    dockHistory->setFixedHeight(455);

    QWidget *dockContent = new QWidget(dockHistory);
    dockLayout = new QVBoxLayout(dockContent);

    // Надпись для пустой истории
    emptyHistoryLabel = new QLabel("Журнал истории пуст");
    emptyHistoryLabel->setAlignment(Qt::AlignCenter);
    dockLayout->addWidget(emptyHistoryLabel);

    dockContent->setLayout(dockLayout);
    dockHistory->setWidget(dockContent);

    // Светло-серый фон для истории
    dockContent->setStyleSheet(
        "background-color: rgb(220, 220, 220);"
        "color: rgb(30, 30, 30);"
        "font-family: 'Segoe UI';"
        "font-size: 14px;");

    addDockWidget(Qt::BottomDockWidgetArea, dockHistory);
    dockHistory->hide();

    qApp->installEventFilter(this); // Устанавливаем фильтр событий
}

// Добавление записи в историю
void MainWindow::addHistoryRecord(const QString &expression, const QString &result)
{
    if (!tableHistory)
    {
        tableHistory = new QTableWidget();
        tableHistory->setColumnCount(3);
        QStringList headers{"Выражение", "Результат", "Действия"};
        tableHistory->setHorizontalHeaderLabels(headers);
        tableHistory->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
        tableHistory->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
        tableHistory->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
        tableHistory->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tableHistory->setSelectionBehavior(QAbstractItemView::SelectRows);

        clearHistoryButton = new QPushButton("Очистить историю");
        clearHistoryButton->setStyleSheet("bprder-radius: 6px; border: 2px solid rgb(100, 100, 100); ");
        clearHistoryButton->hide();
        connect(clearHistoryButton, &QPushButton::clicked, this, [=](){
            delete tableHistory;
            tableHistory = nullptr;
            clearHistoryButton->hide();
            emptyHistoryLabel->show(); });

        dockLayout->insertWidget(0, tableHistory);
        dockLayout->addWidget(clearHistoryButton);
    }

    int row = tableHistory->rowCount();
    tableHistory->insertRow(row);

    tableHistory->setItem(row, 0, new QTableWidgetItem(expression)); // Выражение
    tableHistory->setItem(row, 1, new QTableWidgetItem(result));     // Результат

    // Кнопки для копирования и вставки
    QWidget *buttonsWidget = new QWidget();
    QHBoxLayout *layout = new QHBoxLayout(buttonsWidget);
    layout->setContentsMargins(0, 0, 0, 0);

    QPushButton *btnCopy = new QPushButton("⧉");
    btnCopy->setFixedSize(28, 24);
    btnCopy->setToolTip( "Копировать результат");
    QPushButton *btnInsert = new QPushButton("↩");
    btnInsert->setFixedSize(28, 24);
    btnInsert->setToolTip( "Вставить выражения в поле ввода");


    layout->addWidget(btnCopy);
    layout->addWidget(btnInsert);
    layout->addStretch();
    buttonsWidget->setLayout(layout);
    tableHistory->setCellWidget(row, 2, buttonsWidget);

    connect(btnCopy, &QPushButton::clicked, this, [=]()
            { QApplication::clipboard()->setText(result); });
    connect(btnInsert, &QPushButton::clicked, this, [=]()
            { ui->expressionLine->setText(expression); });

    emptyHistoryLabel->hide();
    tableHistory->show();
    clearHistoryButton->show();
}

// Фильтр событий для скрытия истории при клике вне док-виджета
bool MainWindow::eventFilter(QObject *obj, QEvent *event)
{
    if (dockHistory && dockHistory->isVisible())
    {
        if (event->type() == QEvent::MouseButtonPress)
        {
            QWidget *clicked = QApplication::widgetAt(QCursor::pos());
            if (clicked && !dockHistory->isAncestorOf(clicked) &&
                clicked != dockHistory && clicked != ui->pushButton_History)
            {
                dockHistory->hide();
            }
        }
    }
    return QMainWindow::eventFilter(obj, event);
}

// Слот для копирования результата в буфер обмена
void MainWindow::copyResultToClipboard()
{
    QClipboard *clipboard = QGuiApplication::clipboard();
    clipboard->setText(ui->resultLine->text());
}

// Слот для вставки выражения из буфера обмена
void MainWindow::insertExampleFromClipboard()
{
    QClipboard *clipboard = QGuiApplication::clipboard();
    ui->expressionLine->setText(clipboard->text());
}

// Нормализация выражения: удаление лишних операторов и комбинаций
QString MainWindow::normalizeExpression(const QString &expr)
{
    if (expr.isEmpty())
        return expr;

    QString normalized = expr;

    // Заменяем несколько подряд идущих операторов на последний
    QRegularExpression re("([+\\-*/]){2,}");
    normalized.replace(re, "\\1");

    // Убираем комбинации "+-" или "-+"
    normalized.replace("+-", "-");
    normalized.replace("-+", "-");

    // Убираем комбинации "++" или "--"
    normalized.replace("++", "+");
    normalized.replace("--", "+");

    return normalized;
}

// Слот для смены темы оформления
void MainWindow::on_pushButton_Theme_clicked()
{
    if (isDarkTheme)
    {
        loadTheme("light");
    }
    else
    {
        loadTheme("dark");
    }

    isDarkTheme = !isDarkTheme;

    // Меняем иконку на кнопке
    ui->pushButton_Theme->setText(isDarkTheme ? "☀️" : "🌙");

     // Меняем подсказку
    ui->pushButton_Theme->setToolTip(isDarkTheme
                                     ? "Переключить на светлую тему"
                                     : "Переключить на тёмную тему");
}

// Загрузка темы оформления из файла
void MainWindow::loadTheme(const QString &themeName)
{
    QString fileName = themeName + "-theme.qss";
    QString path = fileName;

    qDebug() << "Загружаем тему:" << path;

    QFile file(path);
    if (file.open(QFile::ReadOnly | QFile::Text))
    {
        QTextStream stream(&file);
        QString styleSheet = stream.readAll();
        qApp->setStyleSheet(styleSheet);
        file.close();
        qDebug() << "Тема успешно загружена:" << themeName;
    }
    else
    {
        qDebug() << "Ошибка загрузки темы:" << path << "Ошибка:" << file.errorString();
    }
}
