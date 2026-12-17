#pragma once

#include "zone.hpp"

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace smarthome
{

class House
{
private:
    static constexpr auto TAG = "house";

    std::string       m_name{"noname"};
    std::vector<Zone> m_zones; // композиция: по значению, как в ЛР 2 — менять не нужно

public:
    explicit House(std::string_view name);

    House()                        = delete;
    House(const House&)            = delete;
    House(House&&)                 = default;
    House& operator=(const House&) = delete;
    House& operator=(House&&)      = default;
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

    // Раньше FindZone возвращала Zone* — сырой указатель.
    // Теперь: индекс в optional (или Zone& из GetZone) — без сырых указателей.
    [[nodiscard]] std::optional<std::size_t> FindZone(std::string_view name) const;

    // Невладеющая ссылка на зону (дом владеет зонами по значению).
    // Предусловие: index < GetZoneCount().
    [[nodiscard]] Zone& GetZone(std::size_t index);

    [[nodiscard]] std::size_t CountAllDevices() const;

    void PrintInfo() const;
};

} // namespace smarthome
