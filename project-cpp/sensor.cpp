#include "sensor.hpp"
#include "journal.hpp"

#include <iostream>

namespace smarthome
{

std::string ToString(MeasurementType type)
{
    switch (type)
    {
    case MeasurementType::Movement:    return "движение";
    case MeasurementType::Temperature: return "температура";
    case MeasurementType::Light:       return "освещённость";
    case MeasurementType::DoorOpen:    return "открытие двери";
    }
    return "?";
}

Sensor::Sensor(std::string_view name, MeasurementType type, int holdTimeSec)
    : BaseDevice{ name }
    , m_type{ type }
    , m_holdTimeSec{ holdTimeSec }
{
    std::cout << "[Sensor] создан \"" << name << "\" (тип: " << ToString(type)
              << ", удержание " << holdTimeSec << " с)\n";
}

Reading Sensor::PublishReading(const std::string& value)
{
    m_lastReading = value;
    return Reading{ value, NowTimestamp() };   // пара «значение + момент времени»
}

std::string Sensor::GetStateLine() const
{
    return "[Датчик] " + m_name + " (" + ToString(m_type) + "): "
         + m_lastReading + ", статус: " + ToString(GetStatus());
}

} // namespace smarthome
