/*
 * expressionparser.cpp
 *
 * Реализация ExpressionParser — парсинг выражений
 * и вычисление комплексных чисел.
 */

#include "expressionparser.h"
#include <QRegularExpression>
#include <QDebug>
#include <cmath>

// Конструктор класса ExpressionParser
ExpressionParser::ExpressionParser() {}

// Главный метод: вычисляет выражение и возвращает результат как комплексное число
ComplexNumber ExpressionParser::evaluate(const QString &expression)
{
    // Разбиваем строку на токены
    QStringList tokens = tokenize(expression);
    // Переводим токены в обратную польскую запись (ОПЗ)
    QStringList rpn = toRPN(tokens);

    qDebug() << "Tokens:" << tokens;
    qDebug() << "RPN:" << rpn;

    // Вычисляем результат по ОПЗ
    return evalRPN(rpn);
}

// Разбивает входную строку выражения на токены
QStringList ExpressionParser::tokenize(const QString &expr)
{
    QString input = expr;
    input.remove(' '); // убираем пробелы

    QStringList tokens;

    for (int i = 0; i < input.size(); ++i)
    {
        QChar c = input[i];

        // Если символ — цифра или точка, собираем число
        if (c.isDigit() || c == '.')
        {
            QString num;
            int j = i;
            while (j < input.size() && (input[j].isDigit() || input[j] == '.'))
                num.append(input[j++]);

            // Проверка: если после числа стоит 'i', это мнимая часть (например, 2i)
            if (j < input.size() && input[j] == 'i')
            {
                tokens.append(num);
                tokens.append("*");
                tokens.append("i");
                j++;
            }
            else
            {
                tokens.append(num);
            }

            i = j - 1;
            continue;
        }

        // Если символ — буква, собираем слово (функция или переменная)
        if (c.isLetter())
        {
            QString word;
            int j = i;
            while (j < input.size() && input[j].isLetter())
                word.append(input[j++]);

            word = word.toLower();

            if (word == "i")
            {
                // Если перед i было число или ')', вставляем умножение
                if (!tokens.isEmpty())
                {
                    QString last = tokens.last();
                    if (isNumber(last) || last == ")" || last == "i")
                        tokens.append("*");
                }
                tokens.append("i");
            }
            else if (isFunction(word))
            {
                tokens.append(word);
            }
            else
            {
                tokens.append(word); // неизвестное слово (на будущее)
            }

            i = j - 1;
            continue;
        }

        // Обработка открывающей скобки
        if (c == '(')
        {
            // Если перед '(' было число, i или ')', вставляем умножение
            if (!tokens.isEmpty())
            {
                QString last = tokens.last();
                if (isNumber(last) || last == ")" || last == "i")
                    tokens.append("*");
            }
            tokens.append("(");
            continue;
        }

        // Обработка закрывающей скобки
        if (c == ')')
        {
            tokens.append(")");
            continue;
        }

        // Обработка унарного + и -
        if ((c == '+' || c == '-') && (i == 0 || tokens.last() == "(" || isOperator(tokens.last())))
        {
            if (i + 1 < input.size() && input[i + 1] == 'i')
            {
                // -i или +i → ±1 * i
                if (c == '-')
                    tokens.append("-1");
                else
                    tokens.append("1");
                tokens.append("*");
                tokens.append("i");
                ++i;
                continue;
            }
            else
            {
                // Число со знаком
                QString num;
                num.append(c);
                int j = i + 1;
                while (j < input.size() && (input[j].isDigit() || input[j] == '.'))
                    num.append(input[j++]);

                if (num.size() > 1)
                {
                    tokens.append(num);
                    i = j - 1;
                    continue;
                }
                else
                {
                    // Унарный + просто игнорируем
                    if (c == '+')
                        continue;
                    // Унарный минус перед скобкой → 0 - (...)
                    tokens.append("0");
                    tokens.append("-");
                    continue;
                }
            }
        }

        // Обработка бинарных операторов
        if (isOperator(QString(c)))
        {
            tokens.append(QString(c));
            continue;
        }

        // Неизвестный символ — добавляем как есть
        tokens.append(QString(c));
    }

    return tokens;
}

// Проверяет, является ли токен мнимым литералом (например, "2i", "-i", "+3.5i")
bool ExpressionParser::isImaginaryLiteral(const QString &token)
{
    if (!token.endsWith('i'))
        return false;
    QString coef = token.left(token.size() - 1); // всё кроме последнего 'i'
    if (coef.isEmpty() || coef == "+" || coef == "-")
        return true;
    bool ok = false;
    coef.toDouble(&ok);
    return ok;
}

// Переводит список токенов в обратную польскую запись (ОПЗ) с помощью алгоритма сортировочной станции
QStringList ExpressionParser::toRPN(const QStringList &tokens)
{
    QStringList output;
    QStack<QString> ops;

    for (const QString &token : tokens)
    {
        // Если токен — число, i или мнимый литерал, добавляем в выход
        if (isNumber(token) || token == "i" || isImaginaryLiteral(token))
        {
            output.append(token);
        }
        // Если токен — функция, кладём в стек
        else if (isFunction(token))
        {
            ops.push(token);
        }
        // Если токен — оператор, обрабатываем приоритеты
        else if (isOperator(token))
        {
            while (!ops.isEmpty() &&
                   (isOperator(ops.top()) || isFunction(ops.top())) &&
                   ((precedence(ops.top()) > precedence(token)) ||
                    (precedence(ops.top()) == precedence(token) && token != "^")))
            {
                output.append(ops.pop());
            }
            ops.push(token);
        }
        // Если токен — открывающая скобка, кладём в стек
        else if (token == "(")
        {
            ops.push(token);
        }
        // Если токен — закрывающая скобка, извлекаем из стека до открывающей
        else if (token == ")")
        {
            while (!ops.isEmpty() && ops.top() != "(")
            {
                output.append(ops.pop());
            }
            if (!ops.isEmpty() && ops.top() == "(")
                ops.pop();

            // Если после скобки функция — извлекаем её
            if (!ops.isEmpty() && isFunction(ops.top()))
            {
                output.append(ops.pop());
            }
        }
        else
        {
            // Неизвестный токен — просто добавим
            output.append(token);
        }
    }

    // Выталкиваем оставшиеся элементы из стека
    while (!ops.isEmpty())
    {
        output.append(ops.pop());
    }

    return output;
}

// Возведение комплексного числа в степень другого комплексного числа через полярную форму
static ComplexNumber powComplex(const ComplexNumber &a, const ComplexNumber &b)
{
    double r = a.modulus();
    const double EPS = 1e-15;

    // Если основание равно 0
    if (r <= EPS)
    {
        double bre = 0.0, bim = 0.0;
        bre = b.real;
        bim = b.imag;
        if (std::abs(bim) < EPS)
        {
            if (bre > 0.0)
                return ComplexNumber(0.0, 0.0);
            if (bre == 0.0)
                return ComplexNumber(1.0, 0.0); // 0^0 трактуем как 1
        }
        // Иначе — неопределено
        return ComplexNumber(std::numeric_limits<double>::quiet_NaN(),
                             std::numeric_limits<double>::quiet_NaN());
    }

    double theta = a.argument(); // угол a
    double ln_r = std::log(r);

    double u = b.real;
    double v = b.imag;

    double magnitude = std::exp(u * ln_r - v * theta);
    double angle = v * ln_r + u * theta;

    double re = magnitude * std::cos(angle);
    double im = magnitude * std::sin(angle);

    return ComplexNumber(re, im);
}

// Вычисляет выражение, представленное в обратной польской записи (ОПЗ)
ComplexNumber ExpressionParser::evalRPN(const QStringList &rpn)
{
    QStack<ComplexNumber> stack;

    for (const QString &token : rpn)
    {
        // Если токен — обычное число
        if (isNumber(token))
        {
            bool ok = false;
            double v = token.toDouble(&ok);
            if (!ok)
            {
                qDebug() << "[evalRPN] failed to parse number:" << token;
                return ComplexNumber(NAN, NAN);
            }
            stack.push(ComplexNumber(v, 0.0));
        }
        // Если токен — просто i
        else if (token == "i")
        {
            stack.push(ComplexNumber(0.0, 1.0));
        }
        // Если токен — мнимый литерал (например, 5i, -i)
        else if (isImaginaryLiteral(token))
        {
            QString coef = token.left(token.size() - 1); // убрать 'i'
            double c = 0.0;
            if (coef.isEmpty() || coef == "+")
                c = 1.0;
            else if (coef == "-")
                c = -1.0;
            else
                c = coef.toDouble();
            stack.push(ComplexNumber(0.0, c));
        }
        // Если токен — оператор
        else if (isOperator(token))
        {
            if (stack.size() < 2)
            {
                qDebug() << "[evalRPN] not enough operands for operator" << token << "stack size =" << stack.size();
                return ComplexNumber(NAN, NAN);
            }

            ComplexNumber b = stack.pop();
            ComplexNumber a = stack.pop();
            ComplexNumber result;

            if (token == "+")
                result = a.add(b);
            else if (token == "-")
                result = a.subtract(b);
            else if (token == "*")
                result = a.multiply(b);
            else if (token == "/")
                result = a.divide(b);
            else if (token == "^")
            {
                // a ^ b
                result = powComplex(a, b);
            }
            else
            {
                qDebug() << "[evalRPN] unknown operator:" << token;
                return ComplexNumber(NAN, NAN);
            }

            stack.push(result);
        }
        // Если токен — функция
        else if (isFunction(token))
        {
            if (stack.isEmpty())
            {
                qDebug() << "[evalRPN] function with empty stack:" << token;
                return ComplexNumber(NAN, NAN);
            }
            ComplexNumber a = stack.pop();
            stack.push(applyFunction(token, a));
        }
        else
        {
            qDebug() << "[evalRPN] unknown token in RPN:" << token;
            return ComplexNumber(NAN, NAN);
        }
    }

    if (stack.isEmpty())
    {
        qDebug() << "[evalRPN] final stack empty";
        return ComplexNumber(NAN, NAN);
    }

    return stack.top();
}

// Возвращает приоритет оператора или функции
int ExpressionParser::precedence(const QString &op)
{
    if (op == "+" || op == "-")
        return 1;
    if (op == "*" || op == "/")
        return 2;
    if (op == "^")
        return 3;
    if (isFunction(op))
        return 4; // функции приоритетнее всех
    return 0;
}

// Проверяет, является ли токен оператором
bool ExpressionParser::isOperator(const QString &token)
{
    return token == "+" || token == "-" || token == "*" || token == "/" || token == "^";
}

// Проверяет, является ли токен числом
bool ExpressionParser::isNumber(const QString &token)
{
    bool ok;
    token.toDouble(&ok);
    return ok;
}

// Проверяет, является ли токен функцией
bool ExpressionParser::isFunction(const QString &token)
{
    return token == "abs" || token == "conj" || token == "arg";
}

// Применяет функцию к комплексному числу
ComplexNumber ExpressionParser::applyFunction(const QString &func, const ComplexNumber &a)
{
    if (func == "abs")
        return ComplexNumber(a.modulus(), 0.0);
    if (func == "arg")
        return ComplexNumber(a.argument(), 0.0);
    if (func == "conj")
        return a.conjugate();
    return ComplexNumber(NAN, NAN);
}
