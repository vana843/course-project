#pragma once

#include "base_device.hpp"
#include "sensor.hpp"

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace smarthome
{

// Состояние жизненного цикла сценария:
// черновик -> активен -> сработал -> отключён (из «отключён» можно в «активен»).
enum class ScenarioState
{
    Draft,
    Active,
    Fired,
    Disabled,
};

[[nodiscard]] std::string ToString(ScenarioState state);

// Действие сценария: команда исполнителю.
struct ScenarioAction
{
    enum class Kind
    {
        TurnOn,         // включить
        TurnOff,        // выключить
        Unlock,         // разблокировать замок (критичное: выполняется с подтверждением)
        SetBrightness,  // задать яркость лампе (параметр передаётся отдельно)
    };

    Kind kind{};
    std::shared_ptr<BaseDevice> target{}; // исполнитель

    [[nodiscard]] static std::string ToString(Kind kind);
};

// Сценарий — правило автоматизации «если условие, то действия»:
// условие — показание датчика внутри окна расписания, действия — команды
// исполнителям. У сценария есть приоритет (разрешает конфликты) и состояние.
class Scenario
{
private:
    std::string m_name;
    int m_priority;                       // выше — важнее
    ScenarioState m_state{ ScenarioState::Draft };
    std::shared_ptr<Sensor> m_sensor;     // датчик-триггер условия
    int m_fromHour;                       // окно расписания [from; to)
    int m_toHour;
    std::vector<ScenarioAction> m_actions;

public:
    Scenario(std::string name, int priority, std::shared_ptr<Sensor> sensor,
             int fromHour, int toHour);

    void AddAction(ScenarioAction action);

    // Жизненный цикл: черновик/отключён -> активен; активен -> отключён
    void Activate();
    void Disable();

    [[nodiscard]] const std::string& GetName() const noexcept { return m_name; }
    [[nodiscard]] int GetPriority() const noexcept { return m_priority; }
    [[nodiscard]] ScenarioState GetState() const noexcept { return m_state; }
    [[nodiscard]] const std::shared_ptr<Sensor>& GetSensor() const noexcept { return m_sensor; }
    [[nodiscard]] const std::vector<ScenarioAction>& GetActions() const noexcept { return m_actions; }
    [[nodiscard]] bool InWindow(int hour) const { return hour >= m_fromHour && hour < m_toHour; }
    [[nodiscard]] int GetFromHour() const noexcept { return m_fromHour; }
    [[nodiscard]] int GetToHour() const noexcept { return m_toHour; }

    void SetState(ScenarioState state) noexcept { m_state = state; } // Fired -> Active
};

} // namespace smarthome
