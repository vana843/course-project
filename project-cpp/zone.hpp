#pragma once

#include "base_device.hpp"

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace smarthome
{

// Зона: агрегация устройств (ЛР 3), устройства — наследники BaseDevice (ЛР 4).
// ЛР 5: проверки правил (ёмкость, дубликаты, активность) теперь БРОСАЮТ исключения.
class Zone
{
private:
    static constexpr std::size_t MAX_DEVICES = 4;

    std::string m_name{"noname"};
    bool m_isActive{true};
    std::vector<std::shared_ptr<BaseDevice>> m_devices;

public:
    explicit Zone(std::string_view name);
    Zone(const Zone&)            = delete;
    Zone(Zone&&)                 = default;
    Zone& operator=(const Zone&) = delete;
    Zone& operator=(Zone&&)      = default;
    ~Zone(); // правило нуля: shared_ptr сами освобождают устройства

    [[nodiscard]] std::string_view GetName() const noexcept { return m_name; }
    [[nodiscard]] bool IsActive() const noexcept { return m_isActive; }
    [[nodiscard]] std::size_t GetDeviceCount() const noexcept { return m_devices.size(); }

    void SetActive(bool active);

    // ЛР 5: нарушения правил -> ИСКЛЮЧЕНИЯ (ZoneCapacityError, DuplicateDeviceError)
    void AddDevice(std::shared_ptr<BaseDevice> device);
    bool RemoveDevice(std::uint64_t id);
    // ЛР 6: ПЕРЕГРУЗКА — одно имя FindDevice, две версии:
    // поиск по инвентарному номеру и поиск по названию
    [[nodiscard]] std::weak_ptr<BaseDevice> FindDevice(std::uint64_t id) const;
    [[nodiscard]] std::weak_ptr<BaseDevice> FindDevice(std::string_view name) const;

    // ЛР 5: неактивная зона -> ZoneInactiveError; датчик команду не принимает
    // (dynamic_cast<ISwitchable*> — п. 5 задания)
    void ExecuteTurnOnAll();
    void PrintContents() const;
    void PrintDevices() const; // список устройств зоны с id (для меню)

    // Доступ к устройствам для сериализации
    [[nodiscard]] const std::vector<std::shared_ptr<BaseDevice>>& Devices() const noexcept
    {
        return m_devices;
    }
};

} // namespace smarthome
