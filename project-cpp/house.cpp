#include "house.hpp"
#include "base_device.hpp"

#include <iostream>

namespace smarthome
{

House::House(std::string_view name)
    : m_name{ name }
{
    std::cout << "[Дом] Создан: \"" << m_name << "\"\n";
}

House::~House()
{
    std::cout << "[Дом] Уничтожен: \"" << m_name << "\" (содержал " << m_zones.size()
              << " зон)\n"; // композиция: зоны уничтожаются вместе с домом
}

void House::AddZone(std::string_view zoneName)
{
    m_zones.reserve(m_zones.size() + 1);
    m_zones.emplace_back(zoneName); // композиция: зона создаётся внутри дома
    std::cout << "[Дом] Добавлена зона \"" << zoneName << "\". Всего зон: " << m_zones.size()
              << "\n";
}

std::optional<std::size_t> House::FindZone(std::string_view name) const
{
    for (std::size_t i = 0; i < m_zones.size(); ++i)
    {
        if (m_zones[i].GetName() == name)
        {
            return i;
        }
    }
    return std::nullopt;
}

Zone& House::GetZone(std::size_t index)
{
    return m_zones.at(index); // бросит исключение при неверном индексе
}

Zone* House::FindDeviceZone(std::uint64_t deviceId)
{
    for (auto& zone : m_zones)
    {
        if (!zone.FindDevice(deviceId).expired())
        {
            return &zone; // устройство стоит в этой зоне
        }
    }
    return nullptr;
}

std::size_t House::CountAllDevices() const
{
    std::size_t total = 0;
    for (const auto& zone : m_zones)
    {
        total += zone.GetDeviceCount();
    }
    return total;
}

void House::PrintInfo() const
{
    std::cout << "=== Дом \"" << m_name << "\" ===\n";
    std::cout << "Зон: " << m_zones.size() << ", всего устройств: " << CountAllDevices() << "\n";
    for (const auto& zone : m_zones)
    {
        zone.PrintContents();
    }
    std::cout << "========================\n";
}

} // namespace smarthome
