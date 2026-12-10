#pragma once

#include "device_log.hpp"

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>

namespace smarthome
{

// Абстрактный базовый класс иерархии устройств умного дома (маска Base*).
// Создать BaseDevice нельзя — только наследников (чисто виртуальный метод).
class BaseDevice
{
private:
    // Статические члены: одно значение на все устройства (п. 11 задания)
    inline static std::uint64_t s_lastId{ 0 };
    inline static std::uint64_t s_createdCount{ 0 };

protected:
    // protected: наследники (Lamp, MotionSensor) работают с этими полями
    // напрямую в своих Describe/GetStateLine, остальному коду доступ закрыт.
    // Ни private (наследникам нужен прямой доступ), ни public (состояние
    // устройства — результат последней успешной команды, его нельзя менять
    // в обход правил базового класса).
    std::uint64_t m_id{};
    std::string m_name{"noname"};
    std::shared_ptr<DeviceLog> m_log{};

    // protected-конструктор: создавать BaseDevice может только наследник
    explicit BaseDevice(std::string_view name);

    // Поверхностная копия: журнал общий с оригиналом (shared_ptr делит его)
    BaseDevice(const BaseDevice& other);
    // this: проверка самоприсваивания и возврат *this
    BaseDevice& operator=(const BaseDevice& other);
    BaseDevice(BaseDevice&& other) noexcept;
    BaseDevice& operator=(BaseDevice&& other) noexcept;

    // Глубокая копия журнала: у копии появляется собственный экземпляр
    void MakeLogOwn();

public:
    virtual ~BaseDevice(); // виртуальный: удаление наследника через BaseDevice*

    static std::uint64_t NextId();
    static std::uint64_t TotalCreated();

    [[nodiscard]] std::string_view GetName() const noexcept
    {
        return m_name;
    }

    [[nodiscard]] std::uint64_t GetId() const noexcept
    {
        return m_id;
    }

    void AddLogLine(std::string_view entry);
    void PrintLog() const;

    // Есть реализация — наследник может дополнить её или заменить полностью
    virtual std::string Describe() const;
    // Чисто виртуальный: у каждого наследника своя строка состояния
    [[nodiscard]] virtual std::string GetStateLine() const = 0;
    // Клонирование через базовый класс: возвращает копию нужного типа
    [[nodiscard]] virtual std::unique_ptr<BaseDevice> Clone() const = 0;

    // Полиморфизм: вызывает Describe() и чисто виртуальный GetStateLine()
    void PrintReport() const;
};

} // namespace smarthome
