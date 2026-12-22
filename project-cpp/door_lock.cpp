#include "door_lock.hpp"
#include "exceptions.hpp"

#include <iostream>

namespace smarthome
{

DoorLock::DoorLock(std::string_view name)
    : BaseDevice{ name }
{
    std::cout << "[DoorLock] замок \"" << name << "\" создан (заблокирован)\n";
}

void DoorLock::Lock()
{
    m_locked = true;
    std::cout << "[DoorLock] \"" << m_name << "\" ЗАБЛОКИРОВАН\n";
}

void DoorLock::Unlock(bool confirmed)
{
    // Критичное действие: без подтверждения — отказ.
    if (!confirmed)
    {
        throw CommandDeniedError{ "разблокировка \"" + m_name
                                  + "\" — критичное действие, требуется подтверждение: отказ" };
    }
    m_locked = false;
    std::cout << "[DoorLock] \"" << m_name << "\" разблокирован (подтверждено пользователем)\n";
}

std::string DoorLock::Describe() const
{
    return "Дверной замок \"" + m_name + "\" — критичное действие требует подтверждения";
}

std::string DoorLock::GetStateLine() const
{
    return "[Замок] " + m_name + ": " + (m_locked ? "ЗАБЛОКИРОВАН" : "разблокирован")
         + ", статус: " + ToString(GetStatus());
}

} // namespace smarthome
