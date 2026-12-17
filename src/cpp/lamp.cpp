#include "lamp.hpp"

#include "motion_sensor.hpp"

#include <iostream>
#include <utility>

namespace smarthome
{

Lamp::Lamp()
    : Lamp{"Безымянная лампа", 50}
{
}

Lamp::Lamp(std::string_view name, int initialBrightness)
    : BaseDevice{name}
{
    if (initialBrightness < BRIGHTNESS_MIN || initialBrightness > BRIGHTNESS_MAX)
    {
        std::cout << "[Лампа] предупреждение: яркость " << initialBrightness
                  << " вне диапазона, установлено 50%\n";
        m_brightness     = 50;
        m_lastBrightness = 50;
    }
    else
    {
        m_brightness     = initialBrightness;
        m_lastBrightness = initialBrightness;
    }
    std::cout << "[Lamp] создана \"" << m_name << "\" (яркость=" << m_brightness << "%)\n";
}

Lamp::Lamp(const Lamp& other)
    : BaseDevice{other}
    , m_isOn{other.m_isOn}
    , m_brightness{other.m_brightness}
    , m_lastBrightness{other.m_lastBrightness}
{
    std::cout << "[Lamp] создана копия \"" << m_name << "\"\n";
}

BaseDevice* Lamp::deepCopy() const
{
    return new Lamp{*this};
}

std::string Lamp::kindName() const
{
    return "Лампа";
}

std::string Lamp::stateLine() const
{
    std::string state = m_isOn ? "ВКЛ" : "ВЫКЛ";
    return m_name + ": " + state + ", яркость " + std::to_string(m_brightness) + "%";
}

std::string Lamp::describe() const
{
    return BaseDevice::describe() + " (лампа)";
}

bool Lamp::turnOn()
{
    if (m_isOn)
    {
        std::cout << "[Lamp] \"" << m_name << "\" уже включена\n";
        return false;
    }
    m_isOn       = true;
    m_brightness = m_lastBrightness;
    std::cout << "[Lamp] \"" << m_name << "\" включена (яркость=" << m_brightness << "%)\n";
    addLogLine("включена, яркость " + std::to_string(m_brightness) + "%");
    return true;
}

bool Lamp::turnOff()
{
    if (!m_isOn)
    {
        std::cout << "[Lamp] \"" << m_name << "\" уже выключена\n";
        return false;
    }
    m_lastBrightness = m_brightness;
    m_isOn           = false;
    std::cout << "[Lamp] \"" << m_name << "\" выключена (запомнена яркость=" << m_lastBrightness
              << "%)\n";
    addLogLine("выключена, запомнена яркость " + std::to_string(m_lastBrightness) + "%");
    return true;
}

bool Lamp::setBrightness(int value)
{
    if (!m_isOn)
    {
        std::cout << "[Lamp] ОШИБКА: \"" << m_name << "\" выключена — яркость не меняется\n";
        addLogLine("попытка изменить яркость выключенной лампы");
        return false;
    }
    if (value < BRIGHTNESS_MIN || value > BRIGHTNESS_MAX)
    {
        std::cout << "[Lamp] ОШИБКА: яркость " << value << " вне диапазона [" << BRIGHTNESS_MIN
                  << ".." << BRIGHTNESS_MAX << "]. Отклонено\n";
        addLogLine("попытка установить яркость " + std::to_string(value));
        return false;
    }
    m_brightness     = value;
    m_lastBrightness = value;
    std::cout << "[Lamp] \"" << m_name << "\" яркость = " << m_brightness << "%\n";
    addLogLine("яркость установлена " + std::to_string(m_brightness) + "%");
    return true;
}

void Lamp::pairWith(MotionSensor& sensor)
{
    m_pairedSensor = &sensor;
    std::cout << "[Lamp] связываюсь с датчиком, передаю this...\n";
    sensor.acceptLamp(*this);
}

} // namespace smarthome
