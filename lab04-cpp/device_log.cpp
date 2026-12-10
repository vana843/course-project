#include "device_log.hpp"

#include <iostream>

namespace smarthome
{

void DeviceLog::Add(std::string_view entry)
{
    m_entries.emplace_back(entry);
}

void DeviceLog::PrintAll() const
{
    if (m_entries.empty())
    {
        std::cout << "  (журнал пуст)\n";
        return;
    }
    for (const auto& entry : m_entries)
    {
        std::cout << "  [журнал] " << entry << "\n";
    }
}

std::size_t DeviceLog::Size() const
{
    return m_entries.size();
}

} // namespace smarthome
