#include "motion_sensor.hpp"

#include <iostream>

namespace smarthome
{

MotionSensor::MotionSensor(std::string_view name, int holdTimeSec)
    : Sensor{ name, MeasurementType::Movement, holdTimeSec }
{
    std::cout << "[MotionSensor] датчик движения \"" << name << "\" готов к работе\n";
}

} // namespace smarthome
