/*
 * complexnumber.h
 *
 * Определение класса ComplexNumber для работы с комплексными числами.
 * Реализует базовые операции: сложение, вычитание, умножение, деление,
 * вычисление модуля, аргумента и сопряжённого числа.
 *
 */

#ifndef COMPLEXNUMBER_H
#define COMPLEXNUMBER_H

#include <QString>
#include <cmath>

class ComplexNumber
{
public:
    double real;
    double imag;

    // Конструкторы
    ComplexNumber(double r = 0.0, double i = 0.0);

    // Арифметические операции
    ComplexNumber add(const ComplexNumber &other) const;
    ComplexNumber subtract(const ComplexNumber &other) const;
    ComplexNumber multiply(const ComplexNumber &other) const;
    ComplexNumber divide(const ComplexNumber &other) const;

    // Дополнительные функции
    double modulus() const;           // |z|
    double argument() const;          // arg(z)
    ComplexNumber conjugate() const;  // сопряжённое
    ComplexNumber power(int n) const; // z^n

    // Вспомогательные
    QString toString() const; // строковое представление

    QString toAlgebraic() const;       // a + bi
    QString toTrigonometric() const;   // r(cos φ + i sin φ)
    QString toExponential() const;     // r·e^(iφ)

};

#endif // COMPLEXNUMBER_H
