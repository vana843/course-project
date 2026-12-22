#include "thermostat.hpp"
#include "exceptions.hpp"

#include <iostream>

namespace smarthome
{

Thermostat::Thermostat(std::string_view name)
    : BaseDevice{ name }
{
    std::cout << "[Thermostat] создан \"" << GetName() << "\" (текущая=" << m_current
              << "°C, целевая=" << m_target << "°C)\n";
}

Thermostat::~Thermostat() noexcept
{
    std::cout << "[Thermostat] уничтожен \"" << GetName() << "\"\n";
}

bool Thermostat::TurnOn()
{
    EnsureOperable(); // команда только активному устройству
    if (m_isOn)
    {
        std::cout << "[Thermostat] \"" << GetName() << "\" уже работает.\n";
        return false;
    }
    m_isOn = true;
    std::cout << "[Thermostat] \"" << GetName() << "\" включён, греет до " << m_target << "°C\n";
    return true;
}

bool Thermostat::TurnOff()
{
    if (!m_isOn)
    {
        std::cout << "[Thermostat] \"" << GetName() << "\" уже выключен.\n";
        return false;
    }
    m_isOn = false;
    std::cout << "[Thermostat] \"" << GetName() << "\" выключен\n";
    return true;
}

bool Thermostat::IsOn() const
{
    return m_isOn;
}

void Thermostat::SetTarget(int value)
{
    EnsureOperable(); // команда только активному устройству
    if (!m_isOn)
    {
        throw DeviceOffError{ GetName() }; // исключение вместо сообщения
    }
    if (value < TARGET_MIN || value > TARGET_MAX)
    {
        throw ValueRangeError{ "целевая температура " + std::to_string(value)
                               + "°C вне диапазона [" + std::to_string(TARGET_MIN) + ".."
                               + std::to_string(TARGET_MAX) + "] для \"" + std::string{ GetName() }
                               + "\"" };
    }
    m_target = value;
    std::cout << "[Thermostat] \"" << GetName() << "\" целевая температура = " << value << "°C\n";
}

std::string Thermostat::Describe() const
{
    return "Термостат \"" + std::string{GetName()} + "\" — текущая " + std::to_string(m_current)
         + "°C, цель " + std::to_string(m_target) + "°C";
}

std::string Thermostat::GetStateLine() const
{
    return "[Термостат] " + std::string{GetName()} + ": "
         + (m_isOn ? "греет до " + std::to_string(m_target) + "°C" : "выключен");
}

} // namespace smarthome
