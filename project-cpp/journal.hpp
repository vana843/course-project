#pragma once

#include <string>
#include <vector>

namespace smarthome
{

// Типы событий журнала (из описания: команда пользователя, срабатывание
// сценария, изменение показания, отказ в действии).
enum class EventType
{
    UserCommand,
    ScenarioTriggered,
    ReadingChanged,
    ActionDenied,
};

[[nodiscard]] std::string ToString(EventType type);

// Зафиксированный факт: тип + момент времени + описание.
struct Event
{
    EventType type{};
    std::string timestamp{};
    std::string description{};
};

// Журнал: упорядоченная по времени последовательность событий.
// Нельзя редактировать — только пополняется методом Add.
class Journal
{
private:
    std::vector<Event> m_events;

public:
    void Add(EventType type, const std::string& description);
    // Восстановление события из файла сохранения (с исходным временем)
    void RestoreEvent(const Event& event) { m_events.push_back(event); }
    [[nodiscard]] const std::vector<Event>& Events() const noexcept { return m_events; }
    [[nodiscard]] std::size_t Size() const noexcept { return m_events.size(); }
    void PrintAll() const;
};

// Текущее время в формате [ЧЧ:ММ:СС] — момент события.
[[nodiscard]] std::string NowTimestamp();

} // namespace smarthome
