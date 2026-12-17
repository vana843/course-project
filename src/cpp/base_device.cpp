#include "base_device.hpp"

#include <iostream>
#include <memory>
#include <utility>

namespace smarthome
{

BaseDevice::IdType BaseDevice::s_lastId       = 0;
BaseDevice::IdType BaseDevice::s_createdCount = 0;

BaseDevice::BaseDevice(std::string_view name)
    : m_id{++s_lastId}
    , m_name{name}
    , m_log{std::make_shared<DeviceLog>()}
{
    ++s_createdCount;
    std::cout << "[BaseDevice] создан #" << m_id << " \"" << m_name << "\"\n";
}

// Поверхностная копия: shared_ptr копируется - журнал ОБЩИЙ с оригиналом
BaseDevice::BaseDevice(const BaseDevice& other)
    : m_id{++s_lastId}
    , m_name{other.m_name}
    , m_log{other.m_log}
{
    ++s_createdCount;
    std::cout << "[BaseDevice] копия #" << m_id << " \"" << m_name
              << "\" (журнал общий с оригиналом)\n";
}

BaseDevice& BaseDevice::operator=(const BaseDevice& other)
{
    if (this != &other)
    {
        m_name = other.m_name;
        m_log  = other.m_log;
    }
    return *this;
}

BaseDevice::IdType BaseDevice::nextId()
{
    return s_lastId + 1;
}

BaseDevice::IdType BaseDevice::totalCreated()
{
    return s_createdCount;
}

BaseDevice::IdType BaseDevice::getId() const
{
    return m_id;
}

std::string BaseDevice::getName() const
{
    return m_name;
}

void BaseDevice::addLogLine(std::string entry)
{
    m_log->add(std::move(entry));
}

void BaseDevice::printLog() const
{
    m_log->printAll(m_name);
}

void BaseDevice::makeLogOwn()
{
    // Глубокая копия журнала: у копии появляется собственный журнал
    m_log = std::make_shared<DeviceLog>(*m_log);
    std::cout << "[BaseDevice] у копии теперь СВОЙ журнал (глубокая копия содержимого)\n";
}

std::string BaseDevice::describe() const
{
    return kindName() + " \"" + m_name + "\"";
}

void BaseDevice::printReport() const
{
    std::cout << describe() << '\n';
    std::cout << "    " << stateLine() << '\n';
}

} // namespace smarthome
