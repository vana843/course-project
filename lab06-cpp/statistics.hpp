#pragma once

// ============================================================
// Шаблонная функция с концептом (п. 4 задания).
// Функция ВНЕ класса: вычисляет процент, ожидает числовые типы.
// ============================================================

#include <concepts>

namespace smarthome
{

// Концепт: тип — целое или число с плавающей точкой
// (готовые концепты std::integral и std::floating_point из <concepts>)
template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

template <Numeric T>
[[nodiscard]] double Percent(T part, T whole)
{
    if (whole == T{ 0 })
    {
        throw std::invalid_argument{ "Percent: whole == 0" };
    }
    return 100.0 * static_cast<double>(part) / static_cast<double>(whole);
}

// Вызовы с недопустимыми типами НЕ СКОМПИЛИРУЮТСЯ — концепт отклоняет:
// Percent(std::string{ "3" }, std::string{ "12" });  // ошибка: constraints not satisfied
// Percent("3", "12");                                // и это тоже

} // namespace smarthome
