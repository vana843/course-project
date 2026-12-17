#pragma once

#include <compare>
#include <iomanip>
#include <iostream>
#include <string>

namespace smarthome
{

// Денежная сумма — счёт за закупку устройств умного дома (п. 2-3 задания).
// Хранит копейки; складывается, умножается на количество, сравнивается.
class Money
{
private:
    long long m_kopecks{ 0 };

public:
    Money() = default;

    explicit Money(long long rubles, int kopecks = 0)
        : m_kopecks{ rubles * 100 + kopecks }
    {
    }

    // Составное присваивание — метод: меняет сам объект, возвращает ссылку
    Money& operator+=(Money other)
    {
        m_kopecks += other.m_kopecks;
        return *this;
    }

    // Бинарный оператор — свободная функция-друг, выражена через +=
    friend Money operator+(Money left, Money right)
    {
        left += right;
        return left;
    }

    friend Money operator*(Money price, int count)
    {
        price.m_kopecks *= count;
        return price;
    }

    // чтобы работало и количество * цена
    friend Money operator*(int count, Money price)
    {
        return price * count;
    }

    // Все шесть сравнений сразу: ==, !=, <, <=, >, >= (C++20)
    auto operator<=>(const Money&) const = default;

    // Дружественный оператор вывода: левый операнд — поток, а не сумма,
    // поэтому метод быть не может; нужны закрытые копейки — поэтому друг
    friend std::ostream& operator<<(std::ostream& out, Money money)
    {
        return out << money.m_kopecks / 100 << ","
                   << std::setw(2) << std::setfill('0') << money.m_kopecks % 100
                   << std::setfill(' ') << " руб.";
    }
};

} // namespace smarthome
