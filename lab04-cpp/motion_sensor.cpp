#include "motion_sensor.hpp"
#include "lamp.hpp"

#include <iostream>

namespace smarthome
{

MotionSensor::MotionSensor(std::string_view name)
    : BaseDevice{ name }
{
    std::cout << "[MotionSensor] создан \"" << GetName() << "\"\n";
}

MotionSensor::~MotionSensor()
{
    std::cout << "[MotionSensor] уничтожен \"" << GetName() << "\"\n";
}

std::string MotionSensor::GetStateLine() const
{
    return "[Датчик движения] " + std::string{GetName()} + ": "
         + (m_motionDetected ? "движение ОБНАРУЖЕНО" : "спокойно");
}

// Заменяет метод базового класса полностью, без вызова BaseDevice::Describe().
// Использует protected-поля m_id и m_name напрямую — наследникам они нужны,
// остальному коду доступ к ним закрыт.
std::string MotionSensor::Describe() const
{
    return "Датчик движения #" + std::to_string(m_id) + " \"" + m_name
         + "\" (публикует показания, команды не принимает)";
}

std::unique_ptr<BaseDevice> MotionSensor::Clone() const
{
    auto copy = std::make_unique<MotionSensor>(*this);
    copy->MakeLogOwn(); // глубокая копия журнала
    return copy;
}

void MotionSensor::DetectMotion(bool detected)
{
    m_motionDetected = detected;
    std::cout << "[MotionSensor] " << GetName() << ": "
              << (detected ? "движение обнаружено!" : "движения нет") << "\n";
    AddLogLine(detected ? "сработал" : "успокоился");
}

// Принимает this лампы (передача текущего объекта другому объекту)
void MotionSensor::AcceptLamp(const Lamp& lamp)
{
    std::cout << "[MotionSensor] получил this лампы: \"" << lamp.GetName()
              << "\" — теперь я знаю, с какой лампой работать\n";
    AddLogLine("связан с лампой \"" + std::string{lamp.GetName()} + "\"");
}

} // namespace smarthome
