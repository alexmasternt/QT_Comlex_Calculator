#ifndef EXPRESSIONPARSER_H
#define EXPRESSIONPARSER_H

#include <QString>
#include <QStringList>
#include <QStack>
#include "complexnumber.h"

class ExpressionParser
{
public:
    ExpressionParser();

    // Главный метод
    ComplexNumber evaluate(const QString &expression);

private:
    // Этапы обработки
    QStringList tokenize(const QString &expr);
    QStringList toRPN(const QStringList &tokens);
    ComplexNumber evalRPN(const QStringList &rpn);

    // Вспомогательные
    int precedence(const QString &op);
    bool isOperator(const QString &token);
    bool isNumber(const QString &token);
    bool isFunction(const QString &token);

    bool isImaginaryLiteral(const QString &token);

    // Применение функции
    ComplexNumber applyFunction(const QString &func, const ComplexNumber &a);
};

#endif // EXPRESSIONPARSER_H
