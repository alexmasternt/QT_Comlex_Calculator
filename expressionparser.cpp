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

// Конструктор
ExpressionParser::ExpressionParser() {}

// ---------------------- Главный метод ----------------------
ComplexNumber ExpressionParser::evaluate(const QString &expression)
{
    QStringList tokens = tokenize(expression);
    QStringList rpn = toRPN(tokens);

    qDebug() << "Tokens:" << tokens;
    qDebug() << "RPN:" << rpn;

    return evalRPN(rpn);
}

// ---------------------- Разбиение строки на токены ----------------------
QStringList ExpressionParser::tokenize(const QString &expr)
{
    QString input = expr;
    input.remove(' '); // убираем пробелы

    QStringList tokens;
    QString buffer;

    auto flushBuffer = [&]()
    {
        if (!buffer.isEmpty())
        {
            tokens.append(buffer);
            buffer.clear();
        }
    };

    for (int i = 0; i < input.size(); ++i)
    {
        QChar c = input[i];

        // обработка возможного унарного +/- (подписываем число, i или преобразуем -( ... ) -> 0 - ( ... ))
        if (c == '+' || c == '-')
        {
            bool unary = false;
            if (i == 0)
                unary = true;
            else
            {
                QChar prev = input[i - 1];
                if (prev == '(' || prev == '+' || prev == '-' || prev == '*' || prev == '/' || prev == ',')
                    unary = true;
            }

            if (unary)
            {
                // смотрим что идёт дальше
                if (i + 1 < input.size())
                {
                    QChar nxt = input[i + 1];

                    // знак перед числом (включая возможный trailing 'i')
                    if (nxt.isDigit() || nxt == '.')
                    {
                        QString num;
                        num.append(c); // знак
                        int j = i + 1;
                        while (j < input.size() && (input[j].isDigit() || input[j] == '.'))
                        {
                            num.append(input[j]);
                            ++j;
                        }
                        if (j < input.size() && input[j] == 'i')
                        {
                            num.append('i');
                            ++j;
                        }
                        tokens.append(num);
                        i = j - 1;
                        continue;
                    }

                    // знак перед 'i' -> "+i" / "-i"
                    if (nxt == 'i')
                    {
                        QString num;
                        num.append(c);
                        num.append('i');
                        tokens.append(num);
                        ++i; // потребляем 'i'
                        continue;
                    }

                    // знак перед '(' или перед функцией: делаем "0", "-" чтобы превратить унарный в бинарный
                    if (nxt == '(' || nxt.isLetter())
                    {
                        if (c == '-')
                        {
                            tokens.append("0");
                            tokens.append("-");
                        }
                        // если '+' — просто игнорируем (плюс перед скобкой ничего не меняет)
                        continue;
                    }

                    // иначе — считаем это бинарным (fallback)
                }
                // если знак в конце — добавляем как оператор (необычный случай)
                flushBuffer();
                tokens.append(QString(c));
                continue;
            }
            else
            {
                // бинарный +/-
                flushBuffer();
                tokens.append(QString(c));
                continue;
            }
        }

        // число (включая возможный trailing 'i')
        if (c.isDigit() || c == '.')
        {
            QString num;
            int j = i;
            while (j < input.size() && (input[j].isDigit() || input[j] == '.'))
            {
                num.append(input[j]);
                ++j;
            }
            if (j < input.size() && input[j] == 'i')
            {
                num.append('i');
                ++j;
            }
            tokens.append(num);
            i = j - 1;
            continue;
        }

        // буквы (функции или 'i' как отдельный токен)
        if (c.isLetter())
        {
            QString word;
            int j = i;
            while (j < input.size() && input[j].isLetter())
            {
                word.append(input[j]);
                ++j;
            }
            tokens.append(word);
            i = j - 1;
            continue;
        }

        // прочие символы: скобки, операторы и т.д.
        flushBuffer();
        tokens.append(QString(c));
    }

    // остаток
    if (!buffer.isEmpty())
        tokens.append(buffer);

    return tokens;
}

// ---------------------- Вспомогательная: является ли токеном вида "2i", "-i", "+3.5i" ----------------------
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

// ---------------------- Перевод в обратную польскую запись ----------------------
QStringList ExpressionParser::toRPN(const QStringList &tokens)
{
    QStringList output;
    QStack<QString> ops;

    for (const QString &token : tokens)
    {
        if (isNumber(token) || token == "i" || isImaginaryLiteral(token))
        {
            output.append(token);
        }
        else if (isFunction(token))
        {
            ops.push(token);
        }
        else if (isOperator(token))
        {
            while (!ops.isEmpty() &&
                   (isOperator(ops.top()) || isFunction(ops.top())) &&
                   precedence(ops.top()) >= precedence(token))
            {
                output.append(ops.pop());
            }
            ops.push(token);
        }
        else if (token == "(")
        {
            ops.push(token);
        }
        else if (token == ")")
        {
            while (!ops.isEmpty() && ops.top() != "(")
            {
                output.append(ops.pop());
            }
            if (!ops.isEmpty() && ops.top() == "(")
                ops.pop();

            if (!ops.isEmpty() && isFunction(ops.top()))
            {
                output.append(ops.pop());
            }
        }
        else
        {
            // неизвестный токен — просто добавим (или можно логировать)
            output.append(token);
        }
    }

    while (!ops.isEmpty())
    {
        output.append(ops.pop());
    }

    return output;
}

// ---------------------- Вычисление ОПЗ ----------------------
ComplexNumber ExpressionParser::evalRPN(const QStringList &rpn)
{
    QStack<ComplexNumber> stack;

    for (const QString &token : rpn)
    {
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
        else if (token == "i")
        {
            stack.push(ComplexNumber(0.0, 1.0));
        }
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

            stack.push(result);
        }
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

// ---------------------- Вспомогательные ----------------------
int ExpressionParser::precedence(const QString &op)
{
    if (op == "+" || op == "-")
        return 1;
    if (op == "*" || op == "/")
        return 2;
    if (isFunction(op))
        return 3; // функции приоритетнее
    return 0;
}

bool ExpressionParser::isOperator(const QString &token)
{
    return token == "+" || token == "-" || token == "*" || token == "/";
}

bool ExpressionParser::isNumber(const QString &token)
{
    bool ok;
    token.toDouble(&ok);
    return ok;
}

bool ExpressionParser::isFunction(const QString &token)
{
    return token == "abs" || token == "conj" || token == "arg";
}

// ---------------------- Применение функций ----------------------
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
