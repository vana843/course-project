#pragma once

#include "base_device.hpp"

#include <string>
#include <string_view>

namespace smarthome
{

// Наследник 2, final. Describe() ЗАМЕНЯЕТ метод базового класса полностью.
// НЕ реализует ISwitchable — датчик движением не управляет:
// на нём видно действие dynamic_cast (п. 5 задания).
class MotionSensor final : public BaseDevice
{
private:
    bool m_motionDetected{ false };

public:
    explicit MotionSensor(std::string_view name);

    [[nodiscard]] std::string GetStateLine() const override;
    [[nodiscard]] std::string Describe() const override;
    ~MotionSensor() noexcept override;

    void DetectMotion(bool detected);
};

} // namespace smarthome
