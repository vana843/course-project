#pragma once

#include "zone.hpp"

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace smarthome
{

// Дом КОМПОЗИЦИОННО владеет зонами: зоны создаются и уничтожаются вместе с ним.
class House
{
public:
    explicit House(std::string_view name);
    ~House();

    [[nodiscard]] std::string_view GetName() const
    {
        return m_name;
    }

    [[nodiscard]] std::size_t GetZoneCount() const
    {
        return m_zones.size();
    }

    void AddZone(std::string_view zoneName);
    Zone* GetZone(std::size_t index);
    Zone* FindZone(std::string_view name);

    [[nodiscard]] std::size_t CountAllDevices() const;
    void PrintInfo() const;

private:
    std::string       m_name{"noname"};
    std::vector<Zone> m_zones;
};

} // namespace smarthome
