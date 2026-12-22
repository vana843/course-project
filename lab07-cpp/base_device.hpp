#pragma once

#include "device_log.hpp"

#include <compare>
#include <cstdint>
#include <memory>
#include <string>
#include <string_view>

namespace smarthome
{

class Lamp;
class MotionSensor;

// Абстрактный базовый класс иерархии (маска Base*, из ЛР 4).
class BaseDevice
{
private:
    inline static std::uint64_t s_lastId{ 0 };
    inline static std::uint64_t s_createdCount{ 0 };

protected:
    std::uint64_t m_id{};
    std::string m_name{"noname"};
    std::shared_ptr<DeviceLog> m_log{};

    explicit BaseDevice(std::string_view name);
    BaseDevice(const BaseDevice& other);
    BaseDevice& operator=(const BaseDevice& other);
    BaseDevice(BaseDevice&& other) noexcept;
    BaseDevice& operator=(BaseDevice&& other) noexcept;
    void MakeLogOwn();

public:
    virtual ~BaseDevice() noexcept;

    static std::uint64_t NextId();
    static std::uint64_t TotalCreated();

    [[nodiscard]] std::string_view GetName() const noexcept { return m_name; }
    [[nodiscard]] std::uint64_t GetId() const noexcept { return m_id; }

    // НЕвиртуальный метод — РАННЕЕ связывание (демо из ЛР 5, сохранено)
    [[nodiscard]] std::string Kind() const { return "устройство"; }

    void AddLogLine(std::string_view entry);
    void PrintLog() const;

    // Виртуальный метод — ПОЗДНЕЕ связывание; внутри operator<< печатает
    // описание настоящего типа объекта
    [[nodiscard]] virtual std::string Describe() const;
    [[nodiscard]] virtual std::string GetStateLine() const = 0;

    void PrintReport() const;
};

// Оператор вывода для всей иерархии: дружественность НЕ нужна —
// Describe() открытый, а внутри работает позднее связывание
[[nodiscard]] std::ostream& operator<<(std::ostream& out, const BaseDevice& device);

} // namespace smarthome
