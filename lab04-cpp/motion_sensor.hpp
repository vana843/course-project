#pragma once

#include "base_device.hpp"

namespace smarthome
{

class Lamp; // forward declaration: AcceptLamp(const Lamp&) объявляет только ссылку

// Наследник 2, помечен final: от датчика движения не наследуются (п. 8 задания).
// Describe() ЗАМЕНЯЕТ метод базового класса полностью, без вызова версии базы.
class MotionSensor final : public BaseDevice
{
private:
    bool m_motionDetected{ false };

public:
    explicit MotionSensor(std::string_view name);

    [[nodiscard]] std::string GetStateLine() const override;
    [[nodiscard]] std::string Describe() const override; // без вызова версии базы
    [[nodiscard]] std::unique_ptr<BaseDevice> Clone() const override;
    ~MotionSensor() override;

    void DetectMotion(bool detected);
    void AcceptLamp(const Lamp& lamp); // принимает чужой this (демонстрация this)
};

} // namespace smarthome
