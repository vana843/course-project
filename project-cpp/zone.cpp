#include "zone.hpp"
#include "exceptions.hpp"
#include "iswitchable.hpp"

#include <algorithm>
#include <iostream>
#include <ranges>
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

    // ЛР 7: any_of вместо ручного цикла — есть ли уже такое устройство
    const auto isDuplicate = [&device](const auto& existing) {
        return existing->GetId() == device->GetId();
    };
    if (std::ranges::any_of(m_devices, isDuplicate)) // дубликат -> исключение
    {
        throw DuplicateDeviceError{ m_name, device->GetName() };
    }

    m_devices.push_back(std::move(device));
    std::cout << "[Зона] Добавлена \"" << m_devices.back()->GetName() << "\" в \"" << m_name
              << "\". Устройств: " << m_devices.size() << "\n";
}

bool Zone::RemoveDevice(std::uint64_t id)
{
    // ЛР 7: find_if вместо ручного цикла; итератор используется
    // только ДО erase — после изменения вектора он был бы недействителен
    const auto position = std::ranges::find_if(m_devices, [id](const auto& device) {
        return device->GetId() == id;
    });
    if (position != m_devices.end())
    {
        std::cout << "[Зона] Удалена \"" << (*position)->GetName() << "\" из \"" << m_name
                  << "\".\n";
        m_devices.erase(position);
        return true;
    }
    return false;
}

std::weak_ptr<BaseDevice> Zone::FindDevice(std::uint64_t id) const
{
    // ЛР 7: find_if с лямбдой вместо ручного цикла
    const auto position = std::ranges::find_if(m_devices, [id](const auto& device) {
        return device->GetId() == id;
    });
    if (position != m_devices.end())
    {
        return *position;
    }
    return {};
}

// ЛР 6: перегрузка по названию — то же имя FindDevice, другая версия;
// ЛР 7: тоже find_if — условие передаётся лямбдой
std::weak_ptr<BaseDevice> Zone::FindDevice(std::string_view name) const
{
    const auto position = std::ranges::find_if(m_devices, [name](const auto& device) {
        return device->GetName() == name;
    });
    if (position != m_devices.end())
    {
        return *position;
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
    // ЛР 7: for_each с лямбдой вместо ручного цикла; включить можно только
    // то, что реализует ISwitchable (dynamic_cast: датчик -> nullptr),
    // и только устройства в статусе «активно»
    std::ranges::for_each(m_devices, [](const auto& device) {
        if (!device->IsOperable())
        {
            std::cout << "[Зона] \"" << device->GetName() << "\" — статус \""
                      << ToString(device->GetStatus()) << "\", команду пропускаем\n";
            return;
        }
        if (auto* switchable = dynamic_cast<ISwitchable*>(device.get()))
        {
            switchable->TurnOn();
        }
        else
        {
            std::cout << "[Зона] \"" << device->GetName()
                      << "\" — датчик, команды управления не принимает\n";
        }
    });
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
    // ЛР 7: for_each с лямбдой вместо ручного цикла
    std::ranges::for_each(m_devices, [](const auto& device) {
        std::cout << "    " << device->GetStateLine() << "\n";
    });
}

// Список устройств зоны с инвентарными номерами: меню показывает его
// перед каждым вопросом «id устройства», чтобы не помнить номера
void Zone::PrintDevices() const
{
    std::cout << "  Зона \"" << m_name << "\":\n";
    if (m_devices.empty())
    {
        std::cout << "    (устройств нет)\n";
        return;
    }
    for (const auto& device : m_devices)
    {
        std::cout << "    id " << device->GetId() << " — \"" << device->GetName()
                  << "\" [" << ToString(device->GetStatus()) << "]\n";
    }
}

} // namespace smarthome
