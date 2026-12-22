#include "scenario.hpp"

#include <iostream>

namespace smarthome
{

std::string ToString(ScenarioState state)
{
    switch (state)
    {
    case ScenarioState::Draft:    return "черновик";
    case ScenarioState::Active:   return "активен";
    case ScenarioState::Fired:    return "сработал";
    case ScenarioState::Disabled: return "отключён";
    }
    return "?";
}

std::string ScenarioAction::ToString(Kind kind)
{
    switch (kind)
    {
    case ScenarioAction::Kind::TurnOn:  return "включить";
    case ScenarioAction::Kind::TurnOff: return "выключить";
    case ScenarioAction::Kind::Unlock:  return "разблокировать";
    case ScenarioAction::Kind::SetBrightness: return "задать яркость";
    }
    return "?";
}

Scenario::Scenario(std::string name, int priority, std::shared_ptr<Sensor> sensor,
                   int fromHour, int toHour)
    : m_name{ std::move(name) }
    , m_priority{ priority }
    , m_sensor{ std::move(sensor) }
    , m_fromHour{ fromHour }
    , m_toHour{ toHour }
{
    std::cout << "[Scenario] создан \"" << m_name << "\" (приоритет " << m_priority
              << ", окно " << m_fromHour << ":00-" << m_toHour << ":00, датчик \""
              << m_sensor->GetName() << "\") — статус: черновик\n";
}

void Scenario::AddAction(ScenarioAction action)
{
    auto* target = action.target.get();          // фиксируем ДО перемещения
    const auto kindName = ScenarioAction::ToString(action.kind);
    m_actions.push_back(std::move(action));
    std::cout << "[Scenario] \"" << m_name << "\": действие «" << kindName << "» → \""
              << target->GetName() << "\"\n";
}

void Scenario::Activate()
{
    SetState(ScenarioState::Active);
    std::cout << "[Scenario] \"" << m_name << "\" активирован\n";
}

void Scenario::Disable()
{
    SetState(ScenarioState::Disabled);
    std::cout << "[Scenario] \"" << m_name << "\" отключён\n";
}

} // namespace smarthome
