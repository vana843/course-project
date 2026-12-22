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

// Жизненный цикл устройства: создано -> активировано -> используется ->
// отключено / списано. Списание необратимо.
enum class DeviceStatus
{
    Active,         // активно: принимает команды и участвует в автоматике
    Disabled,       // отключено: в автоматике не участвует, можно вернуть
    Decommissioned, // списано: необратимо, остаётся только в истории
};

[[nodiscard]] std::string ToString(DeviceStatus status);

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
    static std::uint64_t GetLastId() noexcept { return s_lastId; }       // для сериализации
    static void SetLastId(std::uint64_t value) noexcept { s_lastId = value; }

    [[nodiscard]] std::string_view GetName() const noexcept { return m_name; }
    [[nodiscard]] std::uint64_t GetId() const noexcept { return m_id; }
    [[nodiscard]] DeviceStatus GetStatus() const noexcept { return m_status; }
    [[nodiscard]] bool IsOperable() const noexcept { return m_status == DeviceStatus::Active; }

    // Жизненный цикл: активировать / отключить / списать (необратимо)
    void Activate();
    void Deactivate();
    void Decommission();

    // Команду можно отдать только активному устройству;
    // иначе — CommandDeniedError (отказ логируется контроллером).
    void EnsureOperable() const;

    // Восстановление статуса из файла сохранения (тихо, без сообщений)
    void RestoreStatus(DeviceStatus status) noexcept { m_status = status; }

    // Восстановление инвентарного номера из файла: ссылки сценариев и
    // действия сохраняются по id — номера не должны «перепрыгивать»
    void RestoreId(std::uint64_t value) noexcept { m_id = value; }

    // НЕвиртуальный метод — РАННЕЕ связывание (демо из ЛР 5, сохранено)
    [[nodiscard]] std::string Kind() const { return "устройство"; }

    void AddLogLine(std::string_view entry);
    void PrintLog() const;

    // Виртуальный метод — ПОЗДНЕЕ связывание; внутри operator<< печатает
    // описание настоящего типа объекта
    [[nodiscard]] virtual std::string Describe() const;
    [[nodiscard]] virtual std::string GetStateLine() const = 0;

    void PrintReport() const;

protected:
    void SetStatus(DeviceStatus status) noexcept { m_status = status; }

private:
    DeviceStatus m_status{ DeviceStatus::Active };
};

// Оператор вывода для всей иерархии: дружественность НЕ нужна —
// Describe() открытый, а внутри работает позднее связывание
[[nodiscard]] std::ostream& operator<<(std::ostream& out, const BaseDevice& device);

} // namespace smarthome
