#include "controller.hpp"
#include "brightness_policy.hpp"
#include "door_lock.hpp"
#include "exceptions.hpp"
#include "iswitchable.hpp"
#include "lamp.hpp"
#include "motion_sensor.hpp"
#include "thermostat.hpp"

#include <array>
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>

namespace smarthome
{

// ============================================================
// СЕРИАЛИЗАЦИЯ: простая построчная запись «поле|поле|...».
// Автосохранение при выходе, загрузка при старте — состояние
// живёт между запусками программы (файл smart_home.txt).
// Журнал хранится с исходным временем событий.
// ============================================================
bool Controller::Save(const std::string& path) const
{
    std::ofstream out{ path };
    if (!out)
    {
        return false;
    }

    out << "lastId|" << BaseDevice::GetLastId() << "\n";
    out << "house|" << m_house.GetName() << "\n";

    int zoneIdx = 0;
    for (std::size_t i = 0; i < m_house.GetZoneCount(); ++i)
    {
        const Zone& zone = m_house.GetZone(i);
        out << "zone|" << zoneIdx << "|" << zone.GetName() << "|"
            << (zone.IsActive() ? 1 : 0) << "\n";
        for (const auto& device : zone.Devices())
        {
            const int status = static_cast<int>(device->GetStatus());
            if (auto* lamp = dynamic_cast<const Lamp*>(device.get()))
            {
                out << "lamp|" << lamp->GetId() << "|" << lamp->GetName() << "|"
                    << zoneIdx << "|" << status << "|" << (lamp->IsOn() ? 1 : 0) << "|"
                    << lamp->GetBrightness() << "|" << lamp->GetSavedBrightness() << "|"
                    << lamp->GetPolicyIndex() << "\n";
            }
            else if (auto* thermo = dynamic_cast<const Thermostat*>(device.get()))
            {
                out << "thermo|" << thermo->GetId() << "|" << thermo->GetName() << "|"
                    << zoneIdx << "|" << status << "|" << thermo->GetTarget() << "\n";
            }
            else if (auto* sensor = dynamic_cast<const Sensor*>(device.get()))
            {
                out << "sensor|" << sensor->GetId() << "|" << sensor->GetName() << "|"
                    << zoneIdx << "|" << status << "|"
                    << static_cast<int>(sensor->GetType()) << "|" << sensor->GetHoldTimeSec()
                    << "|" << sensor->GetLastReading() << "\n";
            }
            else if (auto* lock = dynamic_cast<const DoorLock*>(device.get()))
            {
                out << "lock|" << lock->GetId() << "|" << lock->GetName() << "|"
                    << zoneIdx << "|" << status << "|" << (lock->IsLocked() ? 1 : 0) << "\n";
            }
        }
        ++zoneIdx;
    }

    for (std::size_t i = 0; i < m_scenarios.size(); ++i)
    {
        const auto& scenario = m_scenarios[i];
        out << "scenario|" << scenario->GetName() << "|" << scenario->GetPriority() << "|"
            << static_cast<int>(scenario->GetState()) << "|"
            << scenario->GetSensor()->GetId() << "|" << scenario->GetFromHour() << "|"
            << scenario->GetToHour() << "\n";
        for (const auto& action : scenario->GetActions())
        {
            out << "action|" << i << "|" << static_cast<int>(action.kind) << "|"
                << action.target->GetId() << "\n";
        }
    }

    for (const auto& event : m_journal.Events())
    {
        out << "event|" << static_cast<int>(event.type) << "|" << event.timestamp << "|"
            << event.description << "\n";
    }
    return true;
}

// Разбор строки сохранения по разделителю '|'
namespace
{
std::vector<std::string> SplitLine(const std::string& line)
{
    std::vector<std::string> parts;
    std::istringstream stream{ line };
    std::string part;
    while (std::getline(stream, part, '|'))
    {
        parts.push_back(part);
    }
    return parts;
}
} // namespace

bool Controller::Load(const std::string& path)
{
    std::ifstream in{ path };
    if (!in)
    {
        return false;
    }

    // Строим систему тихо: вывод при загрузке перенаправляем в буфер,
    // чтобы пользователя не заваливало сообщениями «создан...»
    std::ostringstream sink;
    auto* oldBuffer = std::cout.rdbuf(sink.rdbuf());

    std::vector<std::shared_ptr<BaseDevice>> loaded;            // устройства в порядке файла
    std::vector<std::pair<std::uint64_t, int>> sensorIndexById; // id датчика -> индекс
    std::vector<std::string> pendingNames;
    std::vector<int> pendingPriority;
    std::vector<std::array<int, 3>> pendingStateSensor;         // state | sensorId | -
    std::vector<std::array<int, 2>> pendingWindow;              // from | to
    std::vector<std::array<long, 3>> pendingActions;            // сценарий | вид | устройство
    long lastId = 0;
    int lineNo = 0;

    try
    {
        std::string line;
        while (std::getline(in, line))
        {
            ++lineNo;
            const auto parts = SplitLine(line);
            if (parts.empty())
            {
                continue;
            }
            const auto& tag = parts[0];
            try
            {
                if (tag == "lastId")
                {
                    lastId = std::stol(parts[1]);
                }
                else if (tag == "house")
                {
                    m_house.SetName(parts[1]);
                }
                else if (tag == "zone")
                {
                    m_house.AddZone(parts[2]);
                    if (parts[3] == "0")
                    {
                        m_house.GetZone(std::stoul(parts[1])).SetActive(false);
                    }
                }
                else if (tag == "lamp")
                {
                    std::unique_ptr<IBrightnessPolicy> policy;
                    if (parts[8] == "0")
                    {
                        policy = std::make_unique<EcoBrightnessPolicy>();
                    }
                    else if (parts[8] == "1")
                    {
                        policy = std::make_unique<StandardBrightnessPolicy>();
                    }
                    else
                    {
                        policy = std::make_unique<BrightBrightnessPolicy>();
                    }
                    auto lamp = std::make_shared<Lamp>(parts[2], std::move(policy));
                    lamp->RestoreState(parts[5] == "1", std::stoi(parts[6]), std::stoi(parts[7]));
                    lamp->RestoreStatus(static_cast<DeviceStatus>(std::stoi(parts[4])));
                    AddDevice(lamp, std::stoul(parts[3]));
                    lamp->RestoreId(static_cast<std::uint64_t>(std::stoi(parts[1])));
                    loaded.push_back(lamp);
                }
                else if (tag == "thermo")
                {
                    auto thermo = std::make_shared<Thermostat>(parts[2]);
                    thermo->RestoreTarget(std::stoi(parts[5]));
                    thermo->RestoreStatus(static_cast<DeviceStatus>(std::stoi(parts[4])));
                    AddDevice(thermo, std::stoul(parts[3]));
                    thermo->RestoreId(static_cast<std::uint64_t>(std::stoi(parts[1])));
                    loaded.push_back(thermo);
                }
                else if (tag == "sensor")
                {
                    auto sensor = std::make_shared<MotionSensor>(parts[2], std::stoi(parts[6]));
                    sensor->RestoreStatus(static_cast<DeviceStatus>(std::stoi(parts[4])));
                    sensor->RestoreLastReading(parts[7]);
                    AddDevice(sensor, std::stoul(parts[3]));
                    sensor->RestoreId(static_cast<std::uint64_t>(std::stoi(parts[1])));
                    loaded.push_back(sensor);
                    sensorIndexById.emplace_back(sensor->GetId(),
                                                 static_cast<int>(m_sensors.size()));
                    m_sensors.push_back(sensor);
                }
                else if (tag == "lock")
                {
                    auto lock = std::make_shared<DoorLock>(parts[2]);
                    lock->RestoreStatus(static_cast<DeviceStatus>(std::stoi(parts[4])));
                    lock->RestoreLocked(parts[5] == "1");
                    AddDevice(lock, std::stoul(parts[3]));
                    lock->RestoreId(static_cast<std::uint64_t>(std::stoi(parts[1])));
                    loaded.push_back(lock);
                }
                else if (tag == "scenario")
                {
                    pendingNames.push_back(parts[1]);
                    pendingPriority.push_back(std::stoi(parts[2]));
                    pendingStateSensor.push_back({ std::stoi(parts[3]), std::stoi(parts[4]), 0 });
                    pendingWindow.push_back({ std::stoi(parts[5]), std::stoi(parts[6]) });
                }
                else if (tag == "action")
                {
                    // действия применяются после создания всех сценариев
                    pendingActions.push_back({ std::stol(parts[1]),
                                               std::stol(parts[2]), std::stol(parts[3]) });
                }
                else if (tag == "event")
                {
                    m_journal.RestoreEvent(Event{
                        static_cast<EventType>(std::stoi(parts[1])), parts[2], parts[3] });
                }
            }
            catch (const std::exception& lineError)
            {
                std::cerr << "[Load] строка " << lineNo << " пропущена: "
                          << lineError.what() << "\n";
            }
        }
    }
    catch (...)
    {
        std::cout.rdbuf(oldBuffer);
        throw;
    }

    // Сценарии создаются после устройств: датчик ищется по id
    for (std::size_t i = 0; i < pendingNames.size(); ++i)
    {
        const std::uint64_t sensorId = static_cast<std::uint64_t>(pendingStateSensor[i][1]);
        int sensorIdx = 0;
        for (const auto& [id, index] : sensorIndexById)
        {
            if (id == sensorId)
            {
                sensorIdx = index;
                break;
            }
        }
        auto& scenario = AddScenario(pendingNames[i], pendingPriority[i],
                                     static_cast<std::size_t>(sensorIdx),
                                     pendingWindow[i][0], pendingWindow[i][1]);
        // «Сработал» — отметка факта, а не состояние для хранения:
        // после загрузки сценарий продолжает работать
        auto restoredState = static_cast<ScenarioState>(pendingStateSensor[i][0]);
        scenario.SetState(restoredState == ScenarioState::Fired ? ScenarioState::Active
                                                                : restoredState);
    }

    for (const auto& [scIdx, kindIdx, devId] : pendingActions)
    {
        AddScenarioAction(static_cast<std::size_t>(scIdx),
                          static_cast<ScenarioAction::Kind>(kindIdx),
                          static_cast<std::uint64_t>(devId));
    }

    BaseDevice::SetLastId(static_cast<std::uint64_t>(lastId)); // нумерация продолжается
    std::cout.rdbuf(oldBuffer);

    std::cout << "[Load] состояние загружено: \"" << m_house.GetName() << "\", зон: "
              << m_house.GetZoneCount() << ", устройств: " << loaded.size()
              << ", сценариев: " << m_scenarios.size() << ", событий: " << m_journal.Size()
              << "\n";
    return true;
}

} // namespace smarthome
