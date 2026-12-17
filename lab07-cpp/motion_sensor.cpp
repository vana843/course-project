#include "motion_sensor.hpp"

#include <iostream>

namespace smarthome
{

MotionSensor::MotionSensor(std::string_view name)
    : BaseDevice{ name }
{
    std::cout << "[MotionSensor] создан \"" << GetName() << "\"\n";
}

MotionSensor::~MotionSensor() noexcept
{
    std::cout << "[MotionSensor] уничтожен \"" << GetName() << "\"\n";
}

std::string MotionSensor::GetStateLine() const
{
    return "[Датчик движения] " + std::string{GetName()} + ": "
         + (m_motionDetected ? "движение ОБНАРУЖЕНО" : "спокойно");
}

std::string MotionSensor::Describe() const
{
    return "Датчик движения \"" + std::string{GetName()}
         + "\" — публикует показания, команды управления не принимает";
}

void MotionSensor::DetectMotion(bool detected)
{
    m_motionDetected = detected;
    std::cout << "[MotionSensor] " << GetName() << ": "
              << (detected ? "движение обнаружено!" : "движения нет") << "\n";
    AddLogLine(detected ? "сработал" : "успокоился");
}

} // namespace smarthome
