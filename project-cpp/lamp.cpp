#include "lamp.hpp"
#include "exceptions.hpp"

#include <iostream>
#include <utility>

namespace smarthome
{

Lamp::Lamp(std::string_view name, std::unique_ptr<IBrightnessPolicy> policy)
    : BaseDevice{ name }
    , m_policy{ std::move(policy) }
{
    std::cout << "[Lamp] создана \"" << GetName() << "\" (режим: " << m_policy->Name() << ")\n";
}

Lamp::~Lamp() noexcept // noexcept: деструктор не бросает исключений (п. 7)
{
    std::cout << "[Lamp] уничтожена \"" << GetName() << "\"\n";
}

bool Lamp::TurnOn()
{
    EnsureOperable(); // команда только активному устройству
    if (m_isOn)
    {
        std::cout << "[Lamp] \"" << GetName() << "\" уже включена.\n";
        return false;
    }
    m_isOn = true;
    // Выключение яркость не теряет: восстанавливается запомненная,
    // а если её не было — берётся целевая от объекта поведения.
    m_brightness = m_savedBrightness >= 0 ? m_savedBrightness
                                          : m_policy->TargetBrightness();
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
    m_isOn = false;
    m_savedBrightness = m_brightness; // выключили — яркость ЗАПОМНИЛИ
    std::cout << "[Lamp] \"" << GetName() << "\" выключена (яркость запомнена: "
              << m_savedBrightness << "%)\n";
    return true;
}

bool Lamp::IsOn() const
{
    return m_isOn;
}

void Lamp::SetPolicy(std::unique_ptr<IBrightnessPolicy> policy)
{
    m_policy = std::move(policy); // динамическое конфигурирование
    std::cout << "[Lamp] новый режим: \"" << m_policy->Name() << "\"\n";
}

std::string Lamp::PolicyName() const
{
    return m_policy->Name();
}

int Lamp::GetPolicyIndex() const
{
    const std::string name = m_policy->Name();
    if (name == "Экономичный режим")   return 0;
    if (name == "Стандартный режим")   return 1;
    return 2; // максимальный
}

void Lamp::RestoreState(bool on, int brightness, int savedBrightness)
{
    m_isOn = on;
    m_brightness = brightness;
    m_savedBrightness = savedBrightness;
}

// Правило стало ИСКЛЮЧЕНИЕМ: раньше возвращала false с сообщением (ЛР 4)
bool Lamp::SetBrightness(int value)
{
    EnsureOperable(); // команда только активному устройству
    if (!m_isOn)
    {
        throw DeviceOffError{ GetName() }; // создание исключения
    }
    if (value < BRIGHTNESS_MIN || value > BRIGHTNESS_MAX)
    {
        throw ValueRangeError{ "яркость " + std::to_string(value) + " вне диапазона ["
                               + std::to_string(BRIGHTNESS_MIN) + ".."
                               + std::to_string(BRIGHTNESS_MAX) + "] для \""
                               + std::string{ GetName() } + "\"" };
    }
    m_brightness = value;
    std::cout << "[Lamp] \"" << GetName() << "\" яркость = " << value << "%\n";
    return true;
}

std::string Lamp::Describe() const
{
    return BaseDevice::Describe() + " (лампа, режим \"" + m_policy->Name() + "\")";
}

std::string Lamp::GetStateLine() const
{
    return "[Лампа] " + std::string{GetName()} + ": " + (m_isOn ? "ВКЛ" : "ВЫКЛ")
         + ", яркость " + std::to_string(m_brightness) + "% (режим \"" + m_policy->Name()
         + "\")";
}

} // namespace smarthome
