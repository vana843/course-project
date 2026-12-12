#pragma once

#include "lamp.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace smarthome
{

class Zone
{
private:
    static constexpr auto        TAG         = "zone";
    static constexpr std::size_t MAX_DEVICES = 4;

    std::string m_name{"noname"};
    bool m_isActive{true};

    // Агрегация (ЛР 3): раньше был std::vector<Lamp*> — невладеющие указатели.
    // Теперь std::shared_ptr: лампа может иметь несколько владельцев (зона,
    // main), зона НЕ единоличный хозяин, и лампа гарантированно живёт, пока
    // есть хотя бы один владелец. Висячих указателей быть не может.
    std::vector<std::shared_ptr<Lamp>> m_lamps;

public:
    explicit Zone(std::string_view name);

    Zone()                       = delete;
    Zone(const Zone&)            = delete;
    Zone(Zone&&)                 = default;
    Zone& operator=(const Zone&) = delete;
    Zone& operator=(Zone&&)      = default;
    ~Zone();

    [[nodiscard]] std::string_view GetName() const
    {
        return m_name;
    }

    [[nodiscard]] bool IsActive() const
    {
        return m_isActive;
    }

    [[nodiscard]] std::size_t GetDeviceCount() const
    {
        return m_lamps.size();
    }

    void SetActive(bool active);
    bool AddLamp(std::shared_ptr<Lamp> lamp);
    bool RemoveLamp(Lamp::IdType id);

    // Раньше возвращался Lamp* — сырой указатель-наблюдатель.
    // Теперь weak_ptr: наблюдатель, который не продлевает жизнь объекту;
    // перед использованием нужно проверить lock().
    [[nodiscard]] std::weak_ptr<Lamp> FindLamp(Lamp::IdType id) const;

    bool ExecuteTurnOnAll();

    void PrintContents() const;
};

} // namespace smarthome
