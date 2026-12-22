#pragma once

// ============================================================
// ЛР 7: автоматизация умного дома — контейнеры, алгоритмы,
// лямбда-функции, std::variant, std::function, std::span.
// Всё в заголовке: здесь нет кода, требующего .cpp.
// ============================================================

#include "money.hpp"

#include <algorithm>
#include <array>
#include <functional>
#include <iostream>
#include <ranges>
#include <string>
#include <utility>
#include <variant>
#include <vector>

namespace smarthome
{

// ---------- std::array: тарифы за час работы, размер известен заранее ----------
// три режима яркости (Экономичный / Стандартный / Максимальный):
// стоимость часа работы устройства в каждом режиме — всегда три значения
inline const std::array<Money, 3> HOURLY_RATE{
    Money{ 0, 5 },   // экономичный режим: 0,05 руб. в час
    Money{ 0, 10 },  // стандартный: 0,10 руб. в час
    Money{ 0, 20 },  // максимальный: 0,20 руб. в час
};

// ---------- журнал срабатываний датчиков ----------
// ЛР 7: простая структура записи (как «выдача» в библиотеке)
struct Trigger
{
    std::string sensorName{}; // какой датчик сработал
    int minutesAgo{ 0 };      // сколько минут назад
    bool handled{ false };    // обработала ли автоматика
};

// ---------- std::span: одна функция суммирует и вектор, и массив ----------
// ничего не копирует и ничем не владеет — «окно» на чужие элементы
[[nodiscard]] inline Money Total(std::span<const Money> amounts)
{
    Money sum{};
    std::ranges::for_each(amounts, [&sum](const Money& amount) { sum += amount; });
    return sum;
}

// ---------- std::variant: команда дому приходит разными способами ----------
struct RemoteCommand // с пульта
{
    int buttonCode{};
};

struct VoiceCommand // голосом
{
    std::string phrase{};
};

struct SensorCommand // по событию датчика
{
    std::string sensorName{};
};

using Command = std::variant<RemoteCommand, VoiceCommand, SensorCommand>;

// Все operator() лямбд становятся перегрузками одного имени —
// шаблон из памятки, чтобы передать их в std::visit одним объектом
template <typename... Handlers>
struct Overloaded : Handlers...
{
    using Handlers::operator()...;
};

template <typename... Handlers>
Overloaded(Handlers...) -> Overloaded<Handlers...>;

// ---------- std::function в поле: политика реакции на срабатывание ----------
// раньше (ЛР 5) поведение было объектом класса-наследника интерфейса,
// теперь правило — одна функция, её можно задать лямбдой на месте
class AlertCenter
{
private:
    int m_alertThresholdMin{ 60 }; // срабатывание старше — тревога
    std::vector<Trigger> m_triggers{};
    std::function<std::string(const Trigger&)> m_reaction{};

public:
    void SetReaction(std::function<std::string(const Trigger&)> reaction)
    {
        m_reaction = std::move(reaction);
    }

    [[nodiscard]] std::string React(const Trigger& trigger) const
    {
        return m_reaction(trigger);
    }

    void AddTrigger(Trigger trigger)
    {
        m_triggers.push_back(std::move(trigger));
    }

    // ЛР 7: захват [this] — лямбда читает поле объекта через this->m_alertThresholdMin
    [[nodiscard]] int CountStale() const
    {
        return static_cast<int>(std::ranges::count_if(m_triggers, [this](const Trigger& t) {
            return t.minutesAgo > m_alertThresholdMin; // this->m_alertThresholdMin
        }));
    }

    // ЛР 7: any_of — есть ли непринятая тревога
    [[nodiscard]] bool NeedsAlert() const
    {
        return std::ranges::any_of(m_triggers, [this](const Trigger& t) {
            return t.minutesAgo > m_alertThresholdMin && !t.handled;
        });
    }

    void HandleAll()
    {
        std::ranges::for_each(m_triggers, [](Trigger& t) { t.handled = true; });
    }

    [[nodiscard]] const std::vector<Trigger>& Triggers() const noexcept
    {
        return m_triggers;
    }
};

// ---------- обобщённая лямбда: печать любого контейнера ----------
// параметр auto делает лямбду шаблоном: operator() инстанцируется
// для каждого типа контейнера, как функция-шаблон из ЛР 6
inline const auto printAll = [](const auto& container) {
    std::ranges::for_each(container, [](const auto& element) {
        std::cout << element << "; ";
    });
    std::cout << "\n";
};

} // namespace smarthome
