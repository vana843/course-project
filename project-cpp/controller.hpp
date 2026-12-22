#pragma once

#include "journal.hpp"
#include "house.hpp"
#include "scenario.hpp"

#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace smarthome
{

// Контроллер — «мозг» системы: главный цикл из описания.
// Опрашивает датчики, проверяет условия сценариев, выполняет действия
// (ручные команды и автоматика проходят одни и те же проверки) и пишет
// каждый факт в журнал. Разрешает конфликты по приоритету сценариев.
class Controller
{
private:
    House& m_house;
    Journal& m_journal;
    std::vector<std::shared_ptr<Sensor>> m_sensors;               // все датчики дома
    std::vector<std::unique_ptr<Scenario>> m_scenarios;           // правила автоматизации
    std::map<std::uint64_t, std::string> m_lastReadings;          // датчик -> последнее показание

public:
    Controller(House& house, Journal& journal);

    // Регистрация: датчик создаётся и сразу ставится в зону
    Sensor& AddSensor(const std::string& name, MeasurementType type,
                      int holdTimeSec, std::size_t zoneIndex);
    [[nodiscard]] bool HasSensors() const noexcept { return !m_sensors.empty(); }
    void AddDevice(const std::shared_ptr<BaseDevice>& device, std::size_t zoneIndex);

    // Создание сценария: черновик -> активен
    Scenario& AddScenario(const std::string& name, int priority, std::size_t sensorIndex,
                          int fromHour, int toHour);
    [[nodiscard]] bool ScenarioNameExists(const std::string& name) const;
    void AddScenarioAction(std::size_t scenarioIndex, ScenarioAction::Kind kind,
                           std::uint64_t targetDeviceId);

    // Ручная команда пользователя: те же проверки, что и у действия сценария
    void ExecuteManual(std::uint64_t deviceId, ScenarioAction::Kind kind,
                       bool confirmed, int brightness);

    // Жизненный цикл сценариев: черновик/отключён -> активен; активен -> отключён
    [[nodiscard]] std::size_t GetScenarioCount() const noexcept { return m_scenarios.size(); }
    void ActivateScenario(std::size_t scenarioIndex);
    void ChangeScenario(std::size_t scenarioIndex, bool activate);

    // Симуляция: датчик публикует показание -> событие в журнал
    void SimulateSensor(std::size_t sensorIndex, const std::string& value);

    // Главный цикл: проверка условий сценариев на текущий час
    void RunAutomationTick(int hour);

    // Список устройств по id (перебор зон дома)
    [[nodiscard]] std::shared_ptr<BaseDevice> FindDevice(std::uint64_t deviceId) const;

    void PrintScenarios() const;
    void PrintSensors() const;
    void PrintZones() const;    // зоны с номерами: меню показывает перед выбором
    void PrintDevices() const;  // устройства всех зон с id: перед выбором id

    // Валидация ввода в меню: сколько зон/датчиков существует
    [[nodiscard]] std::size_t GetZoneCount() const noexcept { return m_house.GetZoneCount(); }
    [[nodiscard]] std::size_t GetSensorCount() const noexcept { return m_sensors.size(); }
    [[nodiscard]] bool HasDevices() const;   // есть ли хоть одно устройство в доме

    // Сериализация: сохранение состояния в файл и загрузка из него
    bool Save(const std::string& path) const;
    bool Load(const std::string& path);

private:
    // Одна автоматическая команда с проверками; false — отказ (причина в журнале)
    bool ExecuteScenarioAction(const ScenarioAction& action, bool confirmed);
};

} // namespace smarthome
