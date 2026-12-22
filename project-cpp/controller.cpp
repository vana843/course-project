#include "controller.hpp"
#include "door_lock.hpp"
#include "exceptions.hpp"
#include "iswitchable.hpp"
#include "lamp.hpp"
#include "motion_sensor.hpp"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <ranges>
#include <sstream>

namespace smarthome
{

Controller::Controller(House& house, Journal& journal)
    : m_house{ house }
    , m_journal{ journal }
{
}

Sensor& Controller::AddSensor(const std::string& name, MeasurementType type,
                              int holdTimeSec, std::size_t zoneIndex)
{
    (void)type; // у MotionSensor тип измерения всегда «движение»
    auto sensor = std::make_shared<MotionSensor>(name, holdTimeSec);
    m_sensors.push_back(sensor);
    m_house.GetZone(zoneIndex).AddDevice(sensor);
    return *sensor;
}

void Controller::AddDevice(const std::shared_ptr<BaseDevice>& device, std::size_t zoneIndex)
{
    m_house.GetZone(zoneIndex).AddDevice(device);
}

Scenario& Controller::AddScenario(const std::string& name, int priority,
                                  std::size_t sensorIndex, int fromHour, int toHour)
{
    auto scenario = std::make_unique<Scenario>(name, priority, m_sensors.at(sensorIndex),
                                               fromHour, toHour);
    return *m_scenarios.emplace_back(std::move(scenario));
}

bool Controller::ScenarioNameExists(const std::string& name) const
{
    for (const auto& scenario : m_scenarios)
    {
        if (scenario->GetName() == name)
        {
            return true;
        }
    }
    return false;
}

void Controller::AddScenarioAction(std::size_t scenarioIndex, ScenarioAction::Kind kind,
                                   std::uint64_t targetDeviceId)
{
    auto device = FindDevice(targetDeviceId);
    if (!device)
    {
        std::cout << "  устройство #" << targetDeviceId << " не найдено\n";
        return;
    }
    m_scenarios.at(scenarioIndex)->AddAction(ScenarioAction{ kind, device });
}

void Controller::ActivateScenario(std::size_t scenarioIndex)
{
    m_scenarios.at(scenarioIndex)->Activate();
}

void Controller::ChangeScenario(std::size_t scenarioIndex, bool activate)
{
    if (activate)
    {
        m_scenarios.at(scenarioIndex)->Activate();
    }
    else
    {
        m_scenarios.at(scenarioIndex)->Disable();
    }
}

std::shared_ptr<BaseDevice> Controller::FindDevice(std::uint64_t deviceId) const
{
    for (std::size_t i = 0; i < m_house.GetZoneCount(); ++i)
    {
        if (auto found = m_house.GetZone(i).FindDevice(deviceId); !found.expired())
        {
            return found.lock();
        }
    }
    return nullptr;
}

// Ручная команда пользователя: проходит те же проверки, что и действие
// сценария; любой исход (успех/отказ) попадает в журнал.
void Controller::ExecuteManual(std::uint64_t deviceId, ScenarioAction::Kind kind,
                               bool confirmed, int brightness)
{
    auto device = FindDevice(deviceId);
    if (!device)
    {
        std::cout << "  устройство #" << deviceId << " не найдено\n";
        return;
    }

    try
    {
        device->EnsureOperable();                          // статус: активно
        Zone* zone = m_house.FindDeviceZone(deviceId);
        if (kind == ScenarioAction::Kind::Unlock && zone != nullptr && !zone->IsActive())
        {
            throw CommandDeniedError{ "замок \"" + std::string{device->GetName()}
                                      + "\" нельзя разблокировать: зона отключена" };
        }

        switch (kind)
        {
        case ScenarioAction::Kind::TurnOn:
            if (auto* switchable = dynamic_cast<ISwitchable*>(device.get()))
            {
                switchable->TurnOn();
            }
            else
            {
                throw CommandDeniedError{ "\"" + std::string{device->GetName()}
                                          + "\" не исполнитель — команду принять нельзя" };
            }
            break;
        case ScenarioAction::Kind::TurnOff:
            if (auto* switchable = dynamic_cast<ISwitchable*>(device.get()))
            {
                switchable->TurnOff();
            }
            else
            {
                throw CommandDeniedError{ "\"" + std::string{device->GetName()}
                                          + "\" не исполнитель — команду принять нельзя" };
            }
            break;
        case ScenarioAction::Kind::Unlock:
            if (auto* lock = dynamic_cast<DoorLock*>(device.get()))
            {
                lock->Unlock(confirmed);
            }
            else
            {
                throw CommandDeniedError{ "\"" + std::string{device->GetName()} +  "\" — не замок" };
            }
            break;
        case ScenarioAction::Kind::SetBrightness:
            if (auto* lamp = dynamic_cast<Lamp*>(device.get()))
            {
                lamp->SetBrightness(brightness);   // диапазон проверит лампа
            }
            else
            {
                throw CommandDeniedError{ "\"" + std::string{device->GetName()} +  "\" — не лампа" };
            }
            break;
        }

        m_journal.Add(EventType::UserCommand,
                      "команда «" + ScenarioAction::ToString(kind) + "» устройству \""
                      + std::string{device->GetName()} +  "\" — выполнена");
    }
    catch (const std::exception& error) // ValueRange/DeviceOff/CommandDenied/Zone...
    {
        std::cout << "  [отказ] " << error.what() << "\n";
        m_journal.Add(EventType::ActionDenied, error.what());
    }
}

// Симуляция показания: датчик публикует пару «значение + время», журнал
// получает событие «изменение показания».
void Controller::SimulateSensor(std::size_t sensorIndex, const std::string& value)
{
    auto& sensor = *m_sensors.at(sensorIndex);
    const Reading reading = sensor.PublishReading(value);
    m_lastReadings[sensor.GetId()] = value;
    std::cout << "[Sensor] \"" << sensor.GetName() << "\" показание: " << reading.value
              << " (" << reading.timestamp << ")\n";
    m_journal.Add(EventType::ReadingChanged,
                  "датчик \"" + std::string{sensor.GetName()} +  "\": " + reading.value);
}

// Одна автоматическая команда с проверками (успех/отказ -> журнал)
bool Controller::ExecuteScenarioAction(const ScenarioAction& action, bool confirmed)
{
    auto device = action.target;
    try
    {
        device->EnsureOperable();                                   // статус устройства
        Zone* zone = m_house.FindDeviceZone(device->GetId());
        if (zone != nullptr && !zone->IsActive())                   // активность зоны
        {
            throw ZoneInactiveError{ zone->GetName() };
        }
        if (action.kind == ScenarioAction::Kind::Unlock)
        {
            if (auto* lock = dynamic_cast<DoorLock*>(device.get()))
            {
                lock->Unlock(confirmed);                            // критичное действие
            }
            else
            {
                throw CommandDeniedError{ "\"" + std::string{device->GetName()} +  "\" — не замок" };
            }
        }
        else if (auto* switchable = dynamic_cast<ISwitchable*>(device.get()))
        {
            action.kind == ScenarioAction::Kind::TurnOn ? switchable->TurnOn()
                                                        : switchable->TurnOff();
        }
        else
        {
            throw CommandDeniedError{ "\"" + std::string{device->GetName()}
                                      + "\" не исполнитель — команду принять нельзя" };
        }
        return true;
    }
    catch (const std::exception& error)
    {
        std::cout << "  [отказ] " << error.what() << "\n";
        m_journal.Add(EventType::ActionDenied, error.what());
        return false;
    }
}

// Главный цикл: опрос уже сделан (показания в m_lastReadings); проверяем
// условия сценариев, разрешаем конфликты по приоритету и выполняем действия.
void Controller::RunAutomationTick(int hour)
{
    if (m_scenarios.empty())
    {
        std::cout << "[Controller] сценариев пока нет — автоматике нечего проверять "
                     "(создайте сценарий через пункт 4 меню)\n";
        return;
    }

    std::cout << "[Controller] проверка условий сценариев на " << hour << ":00:\n";

    // 1. Кандидаты: активные сценарии, чьё условие выполнено.
    //    Остальным объясняем причину пропуска — пользователь видит, почему
    //    «ничего не включилось».
    std::vector<Scenario*> firing;
    for (auto& scenario : m_scenarios)
    {
        if (scenario->GetState() != ScenarioState::Active)
        {
            std::cout << "  \"" << scenario->GetName() << "\" — пропущен: сценарий в статусе \""
                      << ToString(scenario->GetState()) << "\" — сейчас не срабатывает\n";
            continue;
        }
        if (!scenario->InWindow(hour))
        {
            std::cout << "  \"" << scenario->GetName() << "\" — пропущен: сейчас "
                      << hour << ":00, а правило работает в окне "
                      << scenario->GetFromHour() << ":00–" << scenario->GetToHour() << ":00\n";
            continue;
        }
        const auto sensorId = scenario->GetSensor()->GetId();
        if (m_lastReadings.find(sensorId) == m_lastReadings.end())
        {
            std::cout << "  \"" << scenario->GetName() << "\" — пропущен: у датчика \""
                      << scenario->GetSensor()->GetName()
                      << "\" ещё нет показаний (дайте ему сработать через пункт 6)\n";
            continue;
        }
        firing.push_back(scenario.get());
    }

    if (firing.empty())
    {
        std::cout << "[Controller] итог: ни у одного сценария не выполнено условие — "
                     "включать ничего не требуется\n";
        return;
    }

    // 2. Приоритеты: сортируем по УБЫВАНИЮ — важные срабатывают первыми
    std::ranges::sort(firing, std::ranges::greater{}, &Scenario::GetPriority);

    // 3. Выполнение с разрешением конфликтов: устройство уже затребовано
    //    более приоритетным сценарием — менее приоритетный подавляется.
    std::map<std::uint64_t, const Scenario*> claimed;
    for (auto* scenario : firing)
    {
        bool suppressed = false;
        for (const auto& action : scenario->GetActions())
        {
            auto it = claimed.find(action.target->GetId());
            if (it != claimed.end() && it->second->GetPriority() > scenario->GetPriority())
            {
                std::cout << "  [подавлен] сценарий \"" << scenario->GetName()
                          << "\" — конфликт по \"" << action.target->GetName()
                          << "\" с \"" << it->second->GetName() << "\"\n";
                m_journal.Add(EventType::ActionDenied,
                              "сценарий \"" + std::string{scenario->GetName()} +  "\" подавлен сценарием \""
                                  + it->second->GetName() + "\"");
                suppressed = true;
                break;
            }
        }
        if (suppressed)
        {
            continue;
        }

        // 4. Выполняем действия сценария (критичное разблокирование — с подтверждением)
        std::cout << "[Controller] сценарий \"" << scenario->GetName() << "\" сработал:\n";
        for (const auto& action : scenario->GetActions())
        {
            claimed[action.target->GetId()] = scenario;
            ExecuteScenarioAction(action, /*confirmed=*/true);
        }
        m_journal.Add(EventType::ScenarioTriggered,
                      "сценарий \"" + std::string{scenario->GetName()} +  "\" сработал");
        scenario->SetState(ScenarioState::Fired);   // «сработал» — отметка факта...
        scenario->SetState(ScenarioState::Active);  // ...и сценарий продолжает работать
    }
}

void Controller::PrintScenarios() const
{
    if (m_scenarios.empty())
    {
        std::cout << "  (сценариев нет)\n";
        return;
    }
    for (std::size_t i = 0; i < m_scenarios.size(); ++i)
    {
        const auto& scenario = m_scenarios[i];
        std::cout << "  [номер " << i << "] \"" << scenario->GetName() << "\" [приоритет "
                  << scenario->GetPriority() << ", " << ToString(scenario->GetState())
                  << ", датчик \"" << scenario->GetSensor()->GetName() << "\"]\n";
        for (const auto& action : scenario->GetActions())
        {
            std::cout << "      -> " << ScenarioAction::ToString(action.kind) << " \""
                      << action.target->GetName() << "\"\n";
        }
    }
}

void Controller::PrintSensors() const
{
    for (std::size_t i = 0; i < m_sensors.size(); ++i)
    {
        std::cout << "  [индекс " << i << "] \"" << m_sensors[i]->GetName() << "\" — последнее: "
                  << m_sensors[i]->GetLastReading() << "\n";
    }
}

// Зоны с номерами: пользователь выбирает номер из показанного списка
void Controller::PrintZones() const
{
    std::cout << "  зоны дома:\n";
    for (std::size_t i = 0; i < m_house.GetZoneCount(); ++i)
    {
        std::cout << "  " << i << " — " << m_house.GetZone(i).GetName() << "\n";
    }
}

// Все устройства дома с id — перед вопросом «id устройства»
void Controller::PrintDevices() const
{
    for (std::size_t i = 0; i < m_house.GetZoneCount(); ++i)
    {
        m_house.GetZone(i).PrintDevices();
    }
}

// Есть ли хоть одно устройство в доме (для проверок меню)
bool Controller::HasDevices() const
{
    for (std::size_t i = 0; i < m_house.GetZoneCount(); ++i)
    {
        if (m_house.GetZone(i).GetDeviceCount() > 0)
        {
            return true;
        }
    }
    return false;
}

} // namespace smarthome
