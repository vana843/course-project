#pragma once

#include "zone.hpp"

#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace smarthome
{

// Дом: КОМПОЗИЦИЯ (ЛР 2) — владеет зонами по значению,
// зоны умирают вместе с домом.
class House
{
private:
    std::string m_name{"noname"};
    std::vector<Zone> m_zones;

public:
    explicit House(std::string_view name);
    House(const House&)            = delete;
    House(House&&)                 = default;
    House& operator=(const House&) = delete;
    House& operator=(House&&)      = default;
    ~House();

    [[nodiscard]] std::string_view GetName() const noexcept { return m_name; }
    void SetName(const std::string& name) { m_name = name; } // для загрузки из файла
    [[nodiscard]] std::size_t GetZoneCount() const noexcept { return m_zones.size(); }

    void AddZone(std::string_view zoneName); // дом сам создаёт зону (композиция)

    // ЛР 3: без сырых указателей — индекс в optional + ссылка из GetZone
    [[nodiscard]] std::optional<std::size_t> FindZone(std::string_view name) const;
    [[nodiscard]] Zone& GetZone(std::size_t index); // предусловие: индекс корректен

    // В какой зоне стоит устройство (nullptr — устройства нет ни в одной зоне)
    [[nodiscard]] Zone* FindDeviceZone(std::uint64_t deviceId);

    [[nodiscard]] std::size_t CountAllDevices() const;
    void PrintInfo() const;
};

} // namespace smarthome
