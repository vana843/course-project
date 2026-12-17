#include "lamp.hpp"
#include "motion_sensor.hpp"

#include <iostream>

namespace smarthome
{

Lamp::Lamp()
    : Lamp{"Безымянная лампа", 50} // делегирование конструктору того же класса
{
}

// Список инициализации: СНАЧАЛА конструктор базового класса, затем поля наследника
Lamp::Lamp(std::string_view name, int initialBrightness)
    : BaseDevice{ name }
    , m_brightness{ initialBrightness >= BRIGHTNESS_MIN && initialBrightness <= BRIGHTNESS_MAX
                        ? initialBrightness
                        : 50 }
    , m_lastBrightness{ m_brightness }
{
    std::cout << "[Lamp] создана \"" << GetName() << "\" (яркость=" << m_brightness << "%)\n";
}

Lamp::~Lamp()
{
    std::cout << "[Lamp] уничтожена \"" << GetName() << "\"\n";
}

bool Lamp::TurnOn()
{
    if (m_isOn)
    {
        std::cout << "[Lamp] \"" << GetName() << "\" уже включена.\n";
        return false;
    }
    m_isOn = true;
    m_brightness = m_lastBrightness;
    std::cout << "[Lamp] \"" << GetName() << "\" включена (яркость=" << m_brightness << "%)\n";
    return true;
}

bool Lamp::TurnOff()
{
    if (!m_isOn)
    {
        std::cout << "[Lamp] \"" << GetName() << "\" уже выключена.\n";
        return false;
    }
    m_lastBrightness = m_brightness;
    m_isOn = false;
    std::cout << "[Lamp] \"" << GetName() << "\" выключена (запомнена яркость="
              << m_lastBrightness << "%)\n";
    return true;
}

bool Lamp::SetBrightness(int value)
{
    if (!m_isOn)
    {
        std::cout << "[Lamp] ОШИБКА: \"" << GetName() << "\" выключена — яркость не меняется.\n";
        return false;
    }
    if (value < BRIGHTNESS_MIN || value > BRIGHTNESS_MAX)
    {
        std::cout << "[Lamp] ОШИБКА: яркость " << value << " вне диапазона ["
                  << BRIGHTNESS_MIN << ".." << BRIGHTNESS_MAX << "]. Отклонено.\n";
        return false;
    }
    m_brightness = value;
    m_lastBrightness = value;
    std::cout << "[Lamp] \"" << GetName() << "\" яркость = " << m_brightness << "%\n";
    return true;
}

std::string Lamp::GetStateLine() const
{
    return "[Лампа] " + std::string{GetName()} + ": "
         + (m_isOn ? "ВКЛ" : "ВЫКЛ") + ", яркость " + std::to_string(m_brightness) + "%";
}

// Дополняет метод базового класса явным вызовом версии базы
std::string Lamp::Describe() const
{
    return BaseDevice::Describe() + " (лампа)";
}

// Поверхностно копирует себя (журнал общий), затем делает журнал собственным
std::unique_ptr<BaseDevice> Lamp::Clone() const
{
    auto copy = std::make_unique<Lamp>(*this); // конструктор копирования Lamp
    copy->MakeLogOwn();                        // глубокая копия журнала
    return copy;
}

// this: передаём текущий объект (лампу) другому объекту (датчику)
void Lamp::PairWith(MotionSensor& sensor) const
{
    std::cout << "[Lamp] связываюсь с датчиком, передаю this...\n";
    sensor.AcceptLamp(*this);
}

} // namespace smarthome
