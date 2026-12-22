#pragma once

#include "base_device.hpp"
#include "sensor.hpp"

#include <string>
#include <string_view>

namespace smarthome
{

// Датчик движения: конкретный датчик с типом «движение» и временем удержания.
// Команды управления не принимает (не ISwitchable) — только публикует показания.
class MotionSensor final : public Sensor
{
public:
    explicit MotionSensor(std::string_view name, int holdTimeSec = 3);
};

} // namespace smarthome
