#include "base_device.hpp"
#include "exceptions.hpp"

#include <iostream>
#include <utility>

namespace smarthome
{

std::string ToString(DeviceStatus status)
{
    switch (status)
    {
    case DeviceStatus::Active:         return "активно";
    case DeviceStatus::Disabled:       return "отключено";
    case DeviceStatus::Decommissioned: return "списано";
    }
    return "?";
}

std::uint64_t BaseDevice::NextId()
{
    return ++s_lastId;
}

std::uint64_t BaseDevice::TotalCreated()
{
    return s_createdCount;
}

// Жизненный цикл: активировать / отключить / списать (необратимо)
void BaseDevice::Activate()
{
    if (m_status == DeviceStatus::Decommissioned)
    {
        throw CommandDeniedError{ "устройство \"" + m_name
                                  + "\" списано — вернуть его в работу нельзя" };
    }
    SetStatus(DeviceStatus::Active);
    std::cout << "[" << m_name << "] статус: активно\n";
}

void BaseDevice::Deactivate()
{
    SetStatus(DeviceStatus::Disabled);
    std::cout << "[" << m_name << "] статус: отключено (можно вернуть в активные)\n";
}

void BaseDevice::Decommission()
{
    SetStatus(DeviceStatus::Decommissioned); // необратимо: обратно не вернуть
    std::cout << "[" << m_name << "] статус: списано (необратимо, остаётся в истории)\n";
}

void BaseDevice::EnsureOperable() const
{
    if (m_status != DeviceStatus::Active)
    {
        throw CommandDeniedError{ "устройство \"" + m_name + "\" в статусе \""
                                  + ToString(m_status) + "\" — команда отклонена" };
    }
}

BaseDevice::BaseDevice(std::string_view name)
    : m_id{ NextId() }
    , m_name{ name }
    , m_log{ std::make_shared<DeviceLog>() }
{
    ++s_createdCount;
    std::cout << "[BaseDevice] создан #" << m_id << " \"" << m_name << "\"\n";
}

BaseDevice::BaseDevice(const BaseDevice& other)
    : m_id{ NextId() }
    , m_name{ other.m_name }
    , m_log{ other.m_log } // поверхностная копия журнала (из ЛР 4)
{
    ++s_createdCount;
    std::cout << "[BaseDevice] копия #" << m_id << " \"" << m_name << "\"\n";
}

BaseDevice& BaseDevice::operator=(const BaseDevice& other)
{
    if (this == &other) // this: самоприсваивание
    {
        return *this;
    }
    m_name = other.m_name;
    m_log = other.m_log;
    return *this;
}

BaseDevice::BaseDevice(BaseDevice&& other) noexcept // noexcept (п. 7 задания)
    : m_id{ other.m_id }
    , m_name{ std::move(other.m_name) }
    , m_log{ std::move(other.m_log) }
{
    ++s_createdCount;
}

BaseDevice& BaseDevice::operator=(BaseDevice&& other) noexcept
{
    if (this == &other)
    {
        return *this;
    }
    m_id = other.m_id;
    m_name = std::move(other.m_name);
    m_log = std::move(other.m_log);
    return *this;
}

BaseDevice::~BaseDevice() noexcept
{
    std::cout << "[BaseDevice] уничтожен #" << m_id << " \"" << m_name << "\"\n";
}

void BaseDevice::MakeLogOwn()
{
    m_log = std::make_shared<DeviceLog>(*m_log);
}

void BaseDevice::AddLogLine(std::string_view entry)
{
    m_log->Add(std::string{ m_name } + ": " + std::string{ entry });
}

void BaseDevice::PrintLog() const
{
    std::cout << "Журнал устройства \"" << m_name << "\":\n";
    m_log->PrintAll();
}

std::string BaseDevice::Describe() const
{
    return "Устройство #" + std::to_string(m_id) + " \"" + m_name + "\"";
}

void BaseDevice::PrintReport() const
{
    std::cout << Describe() << "\n    " << GetStateLine() << "\n";
}

} // namespace smarthome

// Оператор вывода для всей иерархии (ЛР 6): друг не нужен — Describe()
// открытый; внутри оператора работает ПОЗДНЕЕ связывание, поэтому
// std::cout << device печатает описание настоящего типа объекта
std::ostream& smarthome::operator<<(std::ostream& out, const BaseDevice& device)
{
    return out << device.Describe();
}
