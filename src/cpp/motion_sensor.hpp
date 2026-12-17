#pragma once

#include "base_device.hpp"

namespace smarthome
{

class Lamp; // прямое объявление

// Датчик движения: final - от него дальше наследовать запрещено.
// Публикует показания (detectMotion), команды не принимает.
class MotionSensor final : public BaseDevice
{
public:
    explicit MotionSensor(std::string_view name);
    explicit MotionSensor(const MotionSensor& other);

    [[nodiscard]] BaseDevice* deepCopy() const override;
    [[nodiscard]] std::string stateLine() const override;
    [[nodiscard]] std::string describe() const override;
    [[nodiscard]] std::string kindName() const override;

    void detectMotion(bool motion);
    void acceptLamp(Lamp& lamp);

private:
    bool  m_motionDetected{false};
    Lamp* m_linkedLamp{nullptr};
};

} // namespace smarthome
