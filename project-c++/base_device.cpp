#include "base_device.hpp"

#include <iostream>
#include <utility>

namespace smarthome
{

std::uint64_t BaseDevice::NextId()
{
    return ++s_lastId;
}

std::uint64_t BaseDevice::TotalCreated()
{
    return s_createdCount;
}

// protected-конструктор: вызывается только из списков инициализации наследников
BaseDevice::BaseDevice(std::string_view name)
    : m_id{ NextId() } // статический генератор инвентарных номеров
    , m_name{ name }
    , m_log{ std::make_shared<DeviceLog>() }
{
    ++s_createdCount;
    std::cout << "[BaseDevice] создан #" << m_id << " \"" << m_name << "\"\n";
}

// Поверхностная копия: журнал общий с оригиналом (shared_ptr копирует указатель)
BaseDevice::BaseDevice(const BaseDevice& other)
    : m_id{ NextId() }
    , m_name{ other.m_name }
    , m_log{ other.m_log } // поверхностно: делит журнал с оригиналом
{
    ++s_createdCount;
    std::cout << "[BaseDevice] копия #" << m_id << " \"" << m_name
              << "\" (журнал ОБЩИЙ с оригиналом — поверхностная копия)\n";
}

// this: проверка самоприсваивания (a = a не должен ломать объект)
// и возврат *this (цепочка a = b = c)
BaseDevice& BaseDevice::operator=(const BaseDevice& other)
{
    if (this == &other)
    {
        std::cout << "[BaseDevice] самоприсваивание отклонено (this == &other)\n";
        return *this;
    }
    m_name = other.m_name;
    m_log = other.m_log; // семантика копирования: журнал общий
    std::cout << "[BaseDevice] присваивание \"" << other.m_name << "\" (журнал общий)\n";
    return *this;
}

BaseDevice::BaseDevice(BaseDevice&& other) noexcept
    : m_id{ other.m_id }
    , m_name{ std::move(other.m_name) }
    , m_log{ std::move(other.m_log) }
{
    ++s_createdCount;
    std::cout << "[BaseDevice] перемещён #" << m_id << "\n";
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
    std::cout << "[BaseDevice] присваивание перемещением #" << m_id << "\n";
    return *this;
}

BaseDevice::~BaseDevice()
{
    std::cout << "[BaseDevice] уничтожен #" << m_id << " \"" << m_name << "\"\n";
}

void BaseDevice::MakeLogOwn()
{
    m_log = std::make_shared<DeviceLog>(*m_log); // собственный экземпляр журнала
    std::cout << "[BaseDevice] у копии теперь СВОЙ журнал (глубокая копия содержимого)\n";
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
