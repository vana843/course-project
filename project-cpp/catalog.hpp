#pragma once

// ============================================================
// Шаблонный класс (п. 5 задания): каталог устройств умного дома.
// Шаблон ЦЕЛИКОМ в заголовочном файле (требование ЛР 6).
// ============================================================

#include "base_device.hpp"
#include "iswitchable.hpp"

#include <concepts>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace smarthome
{

// Ограничение типа концептом: T — наследник абстрактного класса BaseDevice
template <typename T>
requires std::derived_from<T, BaseDevice>
class Catalog
{
private:
    std::string m_name{};
    std::vector<std::unique_ptr<T>> m_items{};

public:
    explicit Catalog(std::string_view name)
        : m_name{ name }
    {
    }

    void Add(std::unique_ptr<T> item)
    {
        m_items.push_back(std::move(item));
    }

    [[nodiscard]] std::size_t Size() const
    {
        return m_items.size();
    }

    // Тип известен точно: возвращает T&, без dynamic_cast —
    // выигрыш статического полиморфизма перед хранением через базу
    T& operator[](std::size_t index)
    {
        return *m_items.at(index); // at проверяет границы
    }

    // Сколько устройств каталога — исполнителей (ISwitchable)
    [[nodiscard]] std::size_t CountSwitchable() const
    {
        std::size_t count = 0;
        for (const auto& item : m_items)
        {
            if (dynamic_cast<const ISwitchable*>(item.get()))
            {
                ++count;
            }
        }
        return count;
    }

    std::vector<std::unique_ptr<T>> ReleaseAll()
    {
        return std::exchange(m_items, {}); // отдать всё, остаться пустым
    }

    // ШАБЛОННЫЙ МЕТОД: свой параметр U, помимо параметра класса T.
    // Перенять все устройства из каталога наследников U (U должен быть
    // наследником T — иначе ограничение не выполнится и не скомпилируется).
    template <typename U>
    requires std::derived_from<U, T>
    void TakeAll(Catalog<U>& other)
    {
        for (auto& item : other.ReleaseAll())
        {
            m_items.push_back(std::move(item));
        }
    }

    [[nodiscard]] std::string_view GetName() const noexcept
    {
        return m_name;
    }
};

} // namespace smarthome
