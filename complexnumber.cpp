/*
 * complexnumber.cpp
 *
 * Реализация класса ComplexNumber для работы с комплексными числами.
 *
 * Методы включают: сложение, вычитание, умножение, деление,
 * модуль, аргумент, сопряжение, строковое представление.
 *
 */

#include "complexnumber.h"
#include <QRegularExpressionMatch>

#include <QDebug>

// Конструктор
ComplexNumber::ComplexNumber(double r, double i) : real(r), imag(i)
{
    qDebug() << "Создано комплексное число:"
             << "Real =" << real
             << "Imag =" << imag;
}

// Сложение
ComplexNumber ComplexNumber::add(const ComplexNumber &other) const
{
    return ComplexNumber(real + other.real, imag + other.imag);
}

// Вычитание
ComplexNumber ComplexNumber::subtract(const ComplexNumber &other) const
{
    return ComplexNumber(real - other.real, imag - other.imag);
}

// Умножение
ComplexNumber ComplexNumber::multiply(const ComplexNumber &other) const
{
    double r = real * other.real - imag * other.imag;
    double i = real * other.imag + imag * other.real;
    return ComplexNumber(r, i);
}

// Деление
ComplexNumber ComplexNumber::divide(const ComplexNumber &other) const
{
    double denom = other.real * other.real + other.imag * other.imag;
    if (denom == 0.0)
    {
        // Деление на ноль: возвращаем "NaN"
        return ComplexNumber(NAN, NAN);
    }
    double r = (real * other.real + imag * other.imag) / denom;
    double i = (imag * other.real - real * other.imag) / denom;
    return ComplexNumber(r, i);
}

// Модуль
double ComplexNumber::modulus() const
{
    return std::sqrt(real * real + imag * imag);
}

// Аргумент
double ComplexNumber::argument() const
{
    return std::atan2(imag, real);
}

// Сопряжённое
ComplexNumber ComplexNumber::conjugate() const
{
    return ComplexNumber(real, -imag);
}

ComplexNumber ComplexNumber::power(int n) const
{
    // Используем тригонометрическую форму: z = r * (cos φ + i sin φ)
    double r = modulus();
    double phi = argument();

    double r_pow = std::pow(r, n);
    double cos_part = std::cos(n * phi);
    double sin_part = std::sin(n * phi);

    return ComplexNumber(r_pow * cos_part, r_pow * sin_part);
}

// Строковое представление
QString ComplexNumber::toString() const
{
    QString sign = (imag >= 0) ? "+" : "";
    return QString::number(real) + sign + QString::number(imag) + "i";
}

static QString formatNumber(double value)
{
    // проверяем, целое ли число
    if (qFuzzyCompare(value, static_cast<double>(static_cast<long long>(value)))) {
        return QString::number(static_cast<long long>(value));
    }
    return QString::number(value, 'f', 2);
}

QString ComplexNumber::toAlgebraic() const
{
    QString reStr = formatNumber(real);
    QString imStr = formatNumber(imag);

    if (imag >= 0)
        return QString("%1 + %2i").arg(reStr, imStr);
    else
        return QString("%1 - %2i").arg(reStr, formatNumber(-imag));
}

QString ComplexNumber::toTrigonometric() const
{
    double r = std::sqrt(real * real + imag * imag);
    double phi = std::atan2(imag, real);

    return QString("%1 (cos(%2) + i·sin(%2))")
            .arg(formatNumber(r))
            .arg(formatNumber(phi));
}

QString ComplexNumber::toExponential() const
{
    double r = std::sqrt(real * real + imag * imag);
    double phi = std::atan2(imag, real);

    return QString("%1·e^(i·%2)")
            .arg(formatNumber(r))
            .arg(formatNumber(phi));
}

