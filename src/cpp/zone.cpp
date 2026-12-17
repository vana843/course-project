#include "zone.hpp"

#include "lamp.hpp"

#include <iostream>

namespace smarthome
{

Zone::Zone(std::string_view name)
    : m_name{name}
{
    std::cout << "[Зона] Создана: \"" << m_name << "\"\n";
}

void Zone::SetActive(bool active)
{
    m_isActive = active;
    std::cout << "[Зона] \"" << m_name << "\" теперь "
              << (m_isActive ? "АКТИВНА" : "ОТКЛЮЧЕНА") << '\n';
}

bool Zone::AddDevice(BaseDevice* device)
{
    if (device == nullptr)
    {
        std::cout << "[Зона] Нельзя добавить пустой указатель в \"" << m_name << "\"\n";
        return false;
    }
    if (m_devices.size() >= MAX_DEVICES)
    {
        std::cout << "[Зона] ОШИБКА: зона \"" << m_name << "\" заполнена (максимум "
                  << MAX_DEVICES << " устройств)\n";
        return false;
    }
    for (const auto* d : m_devices)
    {
        if (d->getId() == device->getId())
        {
            std::cout << "[Зона] Устройство \"" << device->getName()
                      << "\" уже находится в зоне \"" << m_name << "\"\n";
            return false;
        }
    }
    m_devices.push_back(device);
    std::cout << "[Зона] Добавлено \"" << device->getName() << "\" в \"" << m_name
              << "\". Устройств: " << m_devices.size() << '\n';
    return true;
}

bool Zone::RemoveDevice(BaseDevice::IdType id)
{
    for (auto it = m_devices.begin(); it != m_devices.end(); ++it)
    {
        if ((*it)->getId() == id)
        {
            std::cout << "[Зона] Удалено \"" << (*it)->getName() << "\" из \"" << m_name << "\"\n";
            m_devices.erase(it);
            return true;
        }
    }
    std::cout << "[Зона] Устройство id=" << id << " не найдено в \"" << m_name << "\"\n";
    return false;
}

BaseDevice* Zone::FindDevice(BaseDevice::IdType id) const
{
    for (auto* d : m_devices)
    {
        if (d->getId() == id)
        {
            return d;
        }
    }
    return nullptr;
}

BaseDevice* Zone::GetDevice(std::size_t index) const
{
    if (index >= m_devices.size())
    {
        return nullptr;
    }
    return m_devices[index];
}

bool Zone::ExecuteTurnOnAll()
{
    if (!m_isActive)
    {
        std::cout << "[Зона] ОШИБКА: зона \"" << m_name
                  << "\" ОТКЛЮЧЕНА. Команды автоматики игнорируются\n";
        return false;
    }
    std::cout << "[Зона] Выполняется команда «включить всё» в \"" << m_name << "\"...\n";
    for (auto* device : m_devices)
    {
        // Полиморфизм: команду "включить" понимает только лампа.
        if (auto* lamp = dynamic_cast<Lamp*>(device); lamp != nullptr)
        {
            lamp->turnOn();
        }
        else
        {
            std::cout << "    " << device->getName() << ": команды не принимает\n";
        }
    }
    return true;
}

void Zone::PrintContents() const
{
    std::cout << "Зона \"" << m_name << "\" ["
              << (m_isActive ? "АКТИВНА" : "ОТКЛЮЧЕНА") << ", устройств: "
              << m_devices.size() << "]:\n";
    if (m_devices.empty())
    {
        std::cout << "  (устройств нет)\n";
        return;
    }
    for (const auto* device : m_devices)
    {
        device->printReport();
    }
}

} // namespace smarthome
