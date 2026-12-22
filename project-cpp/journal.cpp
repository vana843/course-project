#include "journal.hpp"

#include <chrono>
#include <ctime>
#include <iostream>

namespace smarthome
{

std::string NowTimestamp()
{
    const std::time_t now = std::time(nullptr);
    std::tm local{};
    localtime_s(&local, &now);
    char buffer[16]{};
    std::strftime(buffer, sizeof(buffer), "%H:%M:%S", &local);
    return buffer;
}

std::string ToString(EventType type)
{
    switch (type)
    {
    case EventType::UserCommand:       return "команда пользователя";
    case EventType::ScenarioTriggered: return "срабатывание сценария";
    case EventType::ReadingChanged:    return "изменение показания";
    case EventType::ActionDenied:      return "отказ в действии";
    }
    return "?";
}

void Journal::Add(EventType type, const std::string& description)
{
    // Журнал нельзя редактировать: события только добавляются,
    // порядок по времени сохраняется.
    m_events.push_back(Event{ type, NowTimestamp(), description });
}

void Journal::PrintAll() const
{
    if (m_events.empty())
    {
        std::cout << "  (журнал пуст)\n";
        return;
    }
    for (const auto& event : m_events)
    {
        std::cout << "  [" << event.timestamp << "] " << ToString(event.type)
                  << ": " << event.description << "\n";
    }
}

} // namespace smarthome
