#include "zone.hpp"
#include "exceptions.hpp"
#include "iswitchable.hpp"

#include <iostream>
#include <utility>

namespace smarthome
{

Zone::Zone(std::string_view name)
    : m_name{ name }
{
    std::cout << "[Зона] Создана: \"" << m_name << "\"\n";
}

Zone::~Zone() = default; // правило нуля: умные указатели всё делают сами

void Zone::SetActive(bool active)
{
    m_isActive = active;
    std::cout << "[Зона] \"" << m_name << "\" теперь " << (m_isActive ? "АКТИВНА" : "ОТКЛЮЧЕНА")
              << "\n";
}

void Zone::AddDevice(std::shared_ptr<BaseDevice> device)
{
    if (!device)
    {
        return; // пустому указателю добавлять нечего (не правило, просто защита)
    }

    if (m_devices.size() >= MAX_DEVICES) // нарушение правила -> исключение
    {
        throw ZoneCapacityError{ m_name, device->GetName() };
    }

    for (const auto& existing : m_devices)
    {
        if (existing->GetId() == device->GetId()) // дубликат -> исключение
        {
            throw DuplicateDeviceError{ m_name, device->GetName() };
        }
    }

    m_devices.push_back(std::move(device));
    std::cout << "[Зона] Добавлена \"" << m_devices.back()->GetName() << "\" в \"" << m_name
              << "\". Устройств: " << m_devices.size() << "\n";
}

bool Zone::RemoveDevice(std::uint64_t id)
{
    for (auto it = m_devices.begin(); it != m_devices.end(); ++it)
    {
        if ((*it)->GetId() == id)
        {
            std::cout << "[Зона] Удалена \"" << (*it)->GetName() << "\" из \"" << m_name << "\".\n";
            m_devices.erase(it);
            return true;
        }
    }
    return false;
}

std::weak_ptr<BaseDevice> Zone::FindDevice(std::uint64_t id) const
{
    for (const auto& device : m_devices)
    {
        if (device->GetId() == id)
        {
            return device;
        }
    }
    return {};
}

// ЛР 6: перегрузка по названию — то же имя FindDevice, другая версия
std::weak_ptr<BaseDevice> Zone::FindDevice(std::string_view name) const
{
    for (const auto& device : m_devices)
    {
        if (device->GetName() == name)
        {
            return device;
        }
    }
    return {};
}

void Zone::ExecuteTurnOnAll()
{
    if (!m_isActive) // неактивная зона -> исключение вместо сообщения
    {
        throw ZoneInactiveError{ m_name };
    }

    std::cout << "[Зона] Выполняется команда «включить всё» в \"" << m_name << "\"...\n";
    for (const auto& device : m_devices)
    {
        // п. 5: включить можно только то, что реализует ISwitchable.
        // dynamic_cast к указателю вернёт nullptr для датчика.
        if (auto* switchable = dynamic_cast<ISwitchable*>(device.get()))
        {
            switchable->TurnOn();
        }
        else
        {
            std::cout << "[Зона] \"" << device->GetName()
                      << "\" — датчик, команды управления не принимает\n";
        }
    }
}

void Zone::PrintContents() const
{
    std::cout << "Зона \"" << m_name << "\" [" << (m_isActive ? "АКТИВНА" : "ОТКЛЮЧЕНА")
              << ", устройств: " << m_devices.size() << "]:\n";
    if (m_devices.empty())
    {
        std::cout << "  (устройств нет)\n";
        return;
    }
    for (const auto& device : m_devices)
    {
        std::cout << "    " << device->GetStateLine() << "\n";
    }
}

} // namespace smarthome
