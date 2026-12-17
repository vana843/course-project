#include "motion_sensor.hpp"

#include "lamp.hpp"

#include <iostream>

namespace smarthome
{

MotionSensor::MotionSensor(std::string_view name)
    : BaseDevice{name}
{
    std::cout << "[MotionSensor] создан \"" << m_name << "\"\n";
}

MotionSensor::MotionSensor(const MotionSensor& other)
    : BaseDevice{other}
    , m_motionDetected{other.m_motionDetected}
{
    std::cout << "[MotionSensor] создана копия \"" << m_name << "\"\n";
}

BaseDevice* MotionSensor::deepCopy() const
{
    return new MotionSensor{*this};
}

std::string MotionSensor::kindName() const
{
    return "Датчик движения";
}

std::string MotionSensor::stateLine() const
{
    return m_name + ": " + (m_motionDetected ? "обнаружено движение" : "спокойно");
}

std::string MotionSensor::describe() const
{
    return BaseDevice::describe() +
           " (публикует показания, команды не принимает)";
}

void MotionSensor::detectMotion(bool motion)
{
    m_motionDetected = motion;
    std::cout << "[MotionSensor] " << m_name << ": "
              << (motion ? "движение обнаружено!" : "движения нет") << '\n';
    if (motion && m_linkedLamp != nullptr)
    {
        std::cout << "[MotionSensor] автоматика: включаю связанную лампу\n";
        m_linkedLamp->turnOn();
    }
}

void MotionSensor::acceptLamp(Lamp& lamp)
{
    m_linkedLamp = &lamp;
    std::cout << "[MotionSensor] получил this лампы: \"" << lamp.getName()
              << "\" — теперь я знаю, с какой лампой работать\n";
}

} // namespace smarthome
