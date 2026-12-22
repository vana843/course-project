#pragma once

#include "base_device.hpp"
#include "iswitchable.hpp"

#include <string>
#include <string_view>

namespace smarthome
{

// Второй реализатор интерфейса ISwitchable (п. 2 задания): термостат —
// тоже исполнитель, умеет включаться и выключаться.
class Thermostat final : public BaseDevice, public ISwitchable
{
private:
    static constexpr int TARGET_MIN = 16;
    static constexpr int TARGET_MAX = 30;

    bool m_isOn{ false };
    int m_target{ 22 };
    int m_current{ 20 };

public:
    // Геттер/восстановление для сериализации (тихо)
    [[nodiscard]] int GetTarget() const noexcept { return m_target; }
    void RestoreTarget(int value) noexcept { m_target = value; }

    explicit Thermostat(std::string_view name);
    ~Thermostat() noexcept override;

    bool TurnOn() override;
    bool TurnOff() override;
    [[nodiscard]] bool IsOn() const override;

    // Правило стало ИСКЛЮЧЕНИЕМ: целевая температура вне [16..30] -> throw
    void SetTarget(int value);

    [[nodiscard]] std::string Describe() const override;
    [[nodiscard]] std::string GetStateLine() const override;
};

} // namespace smarthome
