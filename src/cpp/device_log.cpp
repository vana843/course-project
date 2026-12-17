#include "device_log.hpp"

#include <iostream>

namespace smarthome
{

DeviceLog::DeviceLog(const DeviceLog& other)
    : m_entries{other.m_entries}
{
}

void DeviceLog::add(std::string entry)
{
    m_entries.push_back(std::move(entry));
}

void DeviceLog::printAll(const std::string& deviceName) const
{
    std::cout << "Журнал устройства \"" << deviceName << "\":\n";
    if (m_entries.empty())
    {
        std::cout << "  (записей нет)\n";
        return;
    }
    for (const auto& entry : m_entries)
    {
        std::cout << "  [журнал] " << entry << '\n';
    }
}

std::size_t DeviceLog::size() const
{
    return m_entries.size();
}

} // namespace smarthome
