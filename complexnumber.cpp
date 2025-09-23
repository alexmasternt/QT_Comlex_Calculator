/*
 * complexnumber.cpp
 *
 * Реализация класса ComplexNumber для работы с комплексными числами.
 * Методы включают: сложение, вычитание, умножение, деление,
 * модуль, аргумент, сопряжение, строковое представление.
 */

#include "complexnumber.h"
#include <QRegularExpressionMatch>
#include <QDebug>

// Конструктор комплексного числа
ComplexNumber::ComplexNumber(double r, double i) : real(r), imag(i)
{
    // Выводим значения при создании объекта
    qDebug() << "Создано комплексное число:"
             << "Real =" << real
             << "Imag =" << imag;
}

// Сложение двух комплексных чисел
ComplexNumber ComplexNumber::add(const ComplexNumber &other) const
{
    // Складываем действительные и мнимые части
    return ComplexNumber(real + other.real, imag + other.imag);
}

// Вычитание двух комплексных чисел
ComplexNumber ComplexNumber::subtract(const ComplexNumber &other) const
{
    // Вычитаем действительные и мнимые части
    return ComplexNumber(real - other.real, imag - other.imag);
}

// Умножение двух комплексных чисел
ComplexNumber ComplexNumber::multiply(const ComplexNumber &other) const
{
    // Формула: (a + bi) * (c + di) = (ac - bd) + (ad + bc)i
    double r = real * other.real - imag * other.imag;
    double i = real * other.imag + imag * other.real;
    return ComplexNumber(r, i);
}

// Деление двух комплексных чисел
ComplexNumber ComplexNumber::divide(const ComplexNumber &other) const
{
    // Вычисляем знаменатель
    double denom = other.real * other.real + other.imag * other.imag;
    if (denom == 0.0)
    {
        // Деление на ноль: возвращаем "NaN"
        return ComplexNumber(NAN, NAN);
    }
    // Формула деления: (a + bi) / (c + di)
    double r = (real * other.real + imag * other.imag) / denom;
    double i = (imag * other.real - real * other.imag) / denom;
    return ComplexNumber(r, i);
}

// Модуль комплексного числа
double ComplexNumber::modulus() const
{
    // sqrt(a^2 + b^2)
    return std::sqrt(real * real + imag * imag);
}

// Аргумент комплексного числа
double ComplexNumber::argument() const
{
    // atan2(b, a)
    return std::atan2(imag, real);
}

// Сопряжённое комплексное число
ComplexNumber ComplexNumber::conjugate() const
{
    // Меняем знак мнимой части
    return ComplexNumber(real, -imag);
}

// Возведение комплексного числа в целую степень
ComplexNumber ComplexNumber::power(int n) const
{
    // Используем тригонометрическую форму: z = r * (cos φ + i sin φ)
    double r = modulus();
    double phi = argument();

    double r_pow = std::pow(r, n);       // возводим модуль в степень
    double cos_part = std::cos(n * phi); // косинус n*phi
    double sin_part = std::sin(n * phi); // синус n*phi

    return ComplexNumber(r_pow * cos_part, r_pow * sin_part);
}

// Строковое представление комплексного числа (например, "2+3i")
QString ComplexNumber::toString() const
{
    // Добавляем знак "+" для положительной мнимой части
    QString sign = (imag >= 0) ? "+" : "";
    return QString::number(real) + sign + QString::number(imag) + "i";
}

// Вспомогательная функция для форматирования числа
static QString formatNumber(double value)
{
    // Проверяем, целое ли число
    if (qFuzzyCompare(value, static_cast<double>(static_cast<long long>(value))))
    {
        // Если целое — выводим без дробной части
        return QString::number(static_cast<long long>(value));
    }
    // Иначе — выводим с двумя знаками после запятой
    return QString::number(value, 'f', 2);
}

// Алгебраическая форма (например, "2 + 3i" или "2 - 3i")
QString ComplexNumber::toAlgebraic() const
{
    QString reStr = formatNumber(real);
    QString imStr = formatNumber(imag);

    if (imag >= 0)
        return QString("%1 + %2i").arg(reStr, imStr);
    else
        return QString("%1 - %2i").arg(reStr, formatNumber(-imag));
}

// Тригонометрическая форма (например, "r (cos(phi) + i·sin(phi))")
QString ComplexNumber::toTrigonometric() const
{
    double r = std::sqrt(real * real + imag * imag); // модуль
    double phi = std::atan2(imag, real);             // аргумент

    return QString("%1 (cos(%2) + i·sin(%2))")
        .arg(formatNumber(r))
        .arg(formatNumber(phi));
}

// Показательная форма (например, "r·e^(i·phi)")
QString ComplexNumber::toExponential() const
{
    double r = std::sqrt(real * real + imag * imag); // модуль
    double phi = std::atan2(imag, real);             // аргумент

    return QString("%1·e^(i·%2)")
        .arg(formatNumber(r))
        .arg(formatNumber(phi));
}