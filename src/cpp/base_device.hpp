#pragma once

#include "device_log.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace smarthome
{

// Базовый класс иерархии устройств умного дома.
// Абстрактный: stateLine() и deepCopy() реализуют наследники.
// Статические члены ведут общий счётчик созданных устройств.
class BaseDevice
{
public:
    using IdType = long;

    // Поверхностное копирование: журнал общий с оригиналом.
    BaseDevice(const BaseDevice&);
    BaseDevice& operator=(const BaseDevice&);
    virtual ~BaseDevice() = default;

    static IdType nextId();
    static IdType totalCreated();

    [[nodiscard]] IdType getId() const;
    [[nodiscard]] std::string getName() const;

    void addLogLine(std::string entry);
    void printLog() const;
    void makeLogOwn(); // глубокая копия журнала

    [[nodiscard]] virtual std::string describe() const;
    [[nodiscard]] virtual std::string stateLine() const = 0;
    [[nodiscard]] virtual BaseDevice* deepCopy() const  = 0;

    void printReport() const;

protected:
    explicit BaseDevice(std::string_view name);
    [[nodiscard]] virtual std::string kindName() const = 0;

protected:
    IdType                       m_id;
    std::string                  m_name;
    std::shared_ptr<DeviceLog>   m_log;

private:
    static IdType s_lastId;
    static IdType s_createdCount;
};

} // namespace smarthome
