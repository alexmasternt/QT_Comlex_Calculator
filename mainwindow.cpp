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
#include <QFile>

#include <QClipboard>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLineEdit>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connectSignals();
    initHistoryDock();

    // resultLine только для отображения
    ui->resultLine->setReadOnly(true);
    loadTheme("dark"); // Загружаем темную тему по умолчанию
    ui->pushButton_Theme->setText("🌙");

    connect(ui->expressionLine, &QLineEdit::textChanged, this, [this](const QString &text)
            {
    QString norm = normalizeExpression(text);
    if (norm != text) {
        int pos = ui->expressionLine->cursorPosition();
        ui->expressionLine->setText(norm);
        ui->expressionLine->setCursorPosition(pos);
    } });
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

    connect(ui->pushButton_Delete, &QPushButton::clicked, this, &MainWindow::onDeleteClicked);

    connect(ui->comboBox_form, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::updateResultForm);

    connect(ui->pushButton_History, &QPushButton::clicked, this, [=]()
            {
        if(dockHistory) dockHistory->setVisible(!dockHistory->isVisible()); });

    connect(ui->pushButton_Copy, &QPushButton::clicked, this, &MainWindow::copyResultToClipboard);
    connect(ui->pushButton_Insert, &QPushButton::clicked, this, &MainWindow::insertExampleFromClipboard);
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

void MainWindow::onDeleteClicked()
{
    qDebug() << "Delete clicked";

    int cursorPos = ui->expressionLine->cursorPosition();
    QString text = ui->expressionLine->text();

    if (cursorPos > 0)
    {
        text.remove(cursorPos - 1, 1); // удалить символ перед курсором
        ui->expressionLine->setText(text);
        ui->expressionLine->setCursorPosition(cursorPos - 1); // вернуть курсор на позицию
    }
}

void MainWindow::updateResultForm()
{
    if (!lastResult.has_value())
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

    // === Автоматическое подгонка шрифта ===
    QFont font = ui->resultLine->font();
    int fontSize = font.pointSize();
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

    ui->resultLine->setFont(font);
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
            ui->resultLine->setStyleSheet("color: red; font-size: 14px;");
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

    // --- 6) Добавляем в историю
    addHistoryRecord(expression, ui->resultLine->text());
}

// ---------------- ИНИЦИАЛИЗАЦИЯ ВИДВИЖНОГО ВИДЖЕТА С ТАБЛИЦЕЙ ----------------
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

    // Добавляем нейтральный светло-серый фон
    dockContent->setStyleSheet(
        "background-color: rgb(220, 220, 220);" // светло-серый фон
        "color: rgb(30, 30, 30);"               // тёмный текст для читаемости
        "font-family: 'Segoe UI';"
        "font-size: 14px;");

    addDockWidget(Qt::BottomDockWidgetArea, dockHistory);
    dockHistory->hide();

    qApp->installEventFilter(this);
}

// ---------------- ДОБАВЛЕНИЕ ЗАПИСИ ----------------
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
        clearHistoryButton->hide();
        connect(clearHistoryButton, &QPushButton::clicked, this, [=]()
                {
            delete tableHistory;
            tableHistory = nullptr;
            clearHistoryButton->hide();
            emptyHistoryLabel->show(); });

        dockLayout->insertWidget(0, tableHistory);
        dockLayout->addWidget(clearHistoryButton);
    }

    int row = tableHistory->rowCount();
    tableHistory->insertRow(row);

    tableHistory->setItem(row, 0, new QTableWidgetItem(expression));
    tableHistory->setItem(row, 1, new QTableWidgetItem(result));

    QWidget *buttonsWidget = new QWidget();
    QHBoxLayout *layout = new QHBoxLayout(buttonsWidget);
    layout->setContentsMargins(0, 0, 0, 0);

    QPushButton *btnCopy = new QPushButton("⧉");
    btnCopy->setFixedSize(28, 24);
    QPushButton *btnInsert = new QPushButton("↩");
    btnInsert->setFixedSize(28, 24);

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

// Слот для копирования результата
void MainWindow::copyResultToClipboard()
{
    QClipboard *clipboard = QGuiApplication::clipboard();
    clipboard->setText(ui->resultLine->text());
}

// Слот для вставки примера из буфера
void MainWindow::insertExampleFromClipboard()
{
    QClipboard *clipboard = QGuiApplication::clipboard();
    ui->expressionLine->setText(clipboard->text());
}

QString MainWindow::normalizeExpression(const QString &expr)
{
    if (expr.isEmpty())
        return expr;

    QString normalized = expr;

    // --- 1) Заменяем несколько подряд идущих операторов на последний
    QRegularExpression re("([+\\-*/]){2,}");
    normalized.replace(re, "\\1");

    // --- 2) Убираем комбинации вида "+-" или "-+" → оставляем только "-"
    normalized.replace("+-", "-");
    normalized.replace("-+", "-");

    // --- 3) Убираем комбинации вида "++" или "--" → превращаем в "+"
    normalized.replace("++", "+");
    normalized.replace("--", "+");

    return normalized;
}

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

    // меняем текст на кнопке
    ui->pushButton_Theme->setText(isDarkTheme ? "☀️" : "🌙");
}

void MainWindow::loadTheme(const QString &themeName)
{
    // Файлы лежат рядом с исполняемым файлом в build директории
    QString fileName = themeName + "-theme.qss";
    QString path = fileName; // Или полный путь, если нужно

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

        // Fallback: используем встроенные стили
        // QString fallbackStyle = getFallbackStyle(themeName);
        // qApp->setStyleSheet(fallbackStyle);
    }
}
