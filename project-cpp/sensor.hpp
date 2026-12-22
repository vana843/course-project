#pragma once

#include "base_device.hpp"
#include "reading.hpp"

#include <string>
#include <string_view>

namespace smarthome
{

// Тип измеряемой величины — АТРИБУТ датчика, а не отдельное понятие
// (по описанию области подклассы датчиков не заводятся).
enum class MeasurementType
{
    Movement,   // движение
    Temperature,// температура
    Light,      // освещённость
    DoorOpen,   // открытие двери
};

[[nodiscard]] std::string ToString(MeasurementType type);

// Датчик: только ИЗМЕРЯЕТ и публикует значения; команды управления к нему
// не применяются (у датчика нет ни TurnOn, ни execute).
class Sensor : public BaseDevice
{
private:
    MeasurementType m_type;
    int m_holdTimeSec{ 0 };      // параметр: время удержания

public:
    Sensor(std::string_view name, MeasurementType type, int holdTimeSec);

    [[nodiscard]] MeasurementType GetType() const noexcept { return m_type; }
    [[nodiscard]] int GetHoldTimeSec() const noexcept { return m_holdTimeSec; }
    [[nodiscard]] std::string_view GetLastReading() const noexcept { return m_lastReading; }

    // Восстановление последнего показания из файла сохранения (тихо)
    void RestoreLastReading(const std::string& value) { m_lastReading = value; }

    // Публикует показание: пара «значение + момент времени».
    // Журнал обновляет контроллер (событие «изменение показания»).
    [[nodiscard]] Reading PublishReading(const std::string& value);

    [[nodiscard]] std::string GetStateLine() const override;

protected:
    std::string m_lastReading{ "нет данных" };
};

} // namespace smarthome
