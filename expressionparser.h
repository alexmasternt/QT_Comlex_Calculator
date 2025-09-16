/*
 * expressionparser.h
 *
 * Класс ExpressionParser для разбора и вычисления выражений
 * с комплексными числами. Поддерживает операции:
 * +, -, *, /, скобки, а также мнимую единицу i.
 *
 */

#ifndef EXPRESSIONPARSER_H
#define EXPRESSIONPARSER_H

#include <QString>
#include <QStringList>
#include <QVector>
#include <QStack>
#include "complexnumber.h"

class ExpressionParser
{
public:
    ExpressionParser();

    // Главный метод: принимает строку и возвращает результат
    ComplexNumber evaluate(const QString &expression);

private:
    // Вспомогательные методы
    QStringList tokenize(const QString &expr);     // Разбить строку на токены
    QStringList toRPN(const QStringList &tokens);  // Перевести в обратную польскую запись
    ComplexNumber evalRPN(const QStringList &rpn); // Вычислить выражение в ОПЗ

    int precedence(const QString &op);     // Приоритет операторов
    bool isOperator(const QString &token); // Проверка, оператор ли
    bool isNumber(const QString &token);   // Проверка, число ли
};

#endif // EXPRESSIONPARSER_H
