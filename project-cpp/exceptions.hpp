#pragma once

#include <stdexcept>
#include <string>
#include <string_view>

namespace smarthome
{

// Исключения предметной области (п. 7 задания):
// раньше правила печатали сообщение или молча отказывали — теперь бросают.

// Яркость/целевая температура вне допустимого диапазона.
// Нарушение, которого в корректной программе быть не должно -> std::logic_error
class ValueRangeError : public std::logic_error
{
public:
    explicit ValueRangeError(const std::string& message)
        : std::logic_error{ message }
    {
    }
};

// Команда выключенному устройству — возникает во время работы -> std::runtime_error
class DeviceOffError : public std::runtime_error
{
public:
    explicit DeviceOffError(std::string_view deviceName)
        : std::runtime_error{ "устройство \"" + std::string{ deviceName }
                              + "\" выключено — команда отклонена" }
    {
    }
};

// В зоне нет места (уже 4 устройства)
class ZoneCapacityError : public std::runtime_error
{
public:
    ZoneCapacityError(std::string_view zone, std::string_view device)
        : std::runtime_error{ "зона \"" + std::string{ zone } + "\" заполнена: \""
                              + std::string{ device } + "\" не помещается" }
    {
    }
};

// Это устройство уже стоит в этой зоне -> std::logic_error
class DuplicateDeviceError : public std::logic_error
{
public:
    DuplicateDeviceError(std::string_view zone, std::string_view device)
        : std::logic_error{ "устройство \"" + std::string{ device } + "\" уже в зоне \""
                            + std::string{ zone } + "\"" }
    {
    }
};

// Отказ в команде: нет подтверждения критичного действия, устройство
// списано/отключено, зона отключена при разблокировке замка.
class CommandDeniedError : public std::runtime_error
{
public:
    explicit CommandDeniedError(const std::string& reason)
        : std::runtime_error{ reason }
    {
    }
};

// Автоматика в отключённой зоне
class ZoneInactiveError : public std::runtime_error
{
public:
    explicit ZoneInactiveError(std::string_view zone)
        : std::runtime_error{ "зона \"" + std::string{ zone }
                              + "\" отключена — команды автоматики игнорируются" }
    {
    }
};

} // namespace smarthome
