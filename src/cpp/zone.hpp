#pragma once

#include "base_device.hpp"

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace smarthome
{

// Зона хранит НЕСВОИ указатели на устройства (агрегация).
// Полиморфный контейнер: может содержать и Lamp, и MotionSensor.
class Zone
{
private:
    static constexpr std::size_t MAX_DEVICES = 4;

    std::string                m_name{"noname"};
    bool                       m_isActive{true};
    std::vector<BaseDevice*>   m_devices;

public:
    explicit Zone(std::string_view name);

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
        return m_devices.size();
    }

    void SetActive(bool active);
    bool AddDevice(BaseDevice* device);
    bool RemoveDevice(BaseDevice::IdType id);
    BaseDevice* FindDevice(BaseDevice::IdType id) const;
    BaseDevice* GetDevice(std::size_t index) const;

    bool ExecuteTurnOnAll();

    void PrintContents() const;
};

} // namespace smarthome
