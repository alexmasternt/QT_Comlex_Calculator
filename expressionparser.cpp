/*
 * expressionparser.cpp
 *
 * Реализация ExpressionParser — парсинг выражений
 * и вычисление комплексных чисел.
 *
 */

#include "expressionparser.h"
#include <QRegularExpression>
#include <QDebug>

// Конструктор
ExpressionParser::ExpressionParser() {}

// Главный метод
ComplexNumber ExpressionParser::evaluate(const QString &expression)
{
    QStringList tokens = tokenize(expression);
    QStringList rpn = toRPN(tokens);
    return evalRPN(rpn);
}

// ---------------------- Разбиение строки на токены ----------------------
QStringList ExpressionParser::tokenize(const QString &expr)
{
    QString input = expr;
    input.remove(" "); // убираем пробелы

    QStringList tokens;
    QString number;

    for (int i = 0; i < input.size(); i++)
    {
        QChar c = input[i];

        if (c.isDigit() || c == '.')
        {
            number.append(c);
        }
        else
        {
            if (!number.isEmpty())
            {
                tokens.append(number);
                number.clear();
            }
            if (c == 'i')
            {
                tokens.append("i");
            }
            else
            {
                tokens.append(QString(c));
            }
        }
    }

    if (!number.isEmpty())
        tokens.append(number);

    return tokens;
}

// ---------------------- Перевод в обратную польскую запись ----------------------
QStringList ExpressionParser::toRPN(const QStringList &tokens)
{
    QStringList output;
    QStack<QString> ops;

    for (const QString &token : tokens)
    {
        if (isNumber(token) || token == "i")
        {
            output.append(token);
        }
        else if (isOperator(token))
        {
            while (!ops.isEmpty() && isOperator(ops.top()) &&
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
            stack.push(ComplexNumber(token.toDouble(), 0));
        }
        else if (token == "i")
        {
            stack.push(ComplexNumber(0, 1));
        }
        else if (isOperator(token))
        {
            if (stack.size() < 2)
            {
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
    }

    return stack.isEmpty() ? ComplexNumber(NAN, NAN) : stack.top();
}

// ---------------------- Вспомогательные ----------------------
int ExpressionParser::precedence(const QString &op)
{
    if (op == "+" || op == "-")
        return 1;
    if (op == "*" || op == "/")
        return 2;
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
