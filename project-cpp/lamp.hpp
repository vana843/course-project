#pragma once

#include "base_device.hpp"
#include "brightness_policy.hpp"
#include "iswitchable.hpp"

#include <memory>
#include <string>
#include <string_view>

namespace smarthome
{

// Наследник 1: МНОЖЕСТВЕННОЕ НАСЛЕДОВАНИЕ (п. 3 задания) —
// от абстрактного класса (BaseDevice, состояние) И от интерфейса (ISwitchable, контракт).
// Один базовый класс с состоянием + интерфейсы без полей — без ромба.
class Lamp : public BaseDevice, public ISwitchable
{
private:
    static constexpr int BRIGHTNESS_MIN = 0;
    static constexpr int BRIGHTNESS_MAX = 100;

    bool m_isOn{ false };
    int m_brightness{ 0 };
    int m_savedBrightness{ -1 };   // яркость, запомненная при выключении (-1 = не было)

    // Конфигурирование (п. 6): объект поведения — лампа не решает сама,
    // какой яркости включаться, а поручает это политике.
    std::unique_ptr<IBrightnessPolicy> m_policy;

public:
    // Статическое конфигурирование: правило задаётся при создании лампы
    Lamp(std::string_view name, std::unique_ptr<IBrightnessPolicy> policy);

    ~Lamp() noexcept override;

    // Контракт ISwitchable (реализация интерфейса)
    bool TurnOn() override;
    bool TurnOff() override;
    [[nodiscard]] bool IsOn() const override;

    // Динамическое конфигурирование: подменили политику — изменилось поведение
    void SetPolicy(std::unique_ptr<IBrightnessPolicy> policy);
    [[nodiscard]] std::string PolicyName() const;

    // Раньше (ЛР 4) возвращала false с сообщением — теперь БРОСАЕТ исключение (п. 7)
    bool SetBrightness(int value);

    // РАННЕЕ связывание: невиртуальный метод, СКРЫВАЕТ BaseDevice::Kind()
    [[nodiscard]] std::string Kind() const { return "лампа"; }

    // Геттеры для сериализации
    [[nodiscard]] int GetBrightness() const noexcept { return m_brightness; }
    [[nodiscard]] int GetSavedBrightness() const noexcept { return m_savedBrightness; }
    [[nodiscard]] int GetPolicyIndex() const;   // 0 экод / 1 стандарт / 2 максимальный

    // Восстановление состояния из файла сохранения (тихо)
    void RestoreState(bool on, int brightness, int savedBrightness);

    // ПОЗДНЕЕ связывание: override — дополняет виртуальный метод базы
    [[nodiscard]] std::string Describe() const override;

    // состояние для PrintReport (реализация чисто виртуального метода базы)
    [[nodiscard]] std::string GetStateLine() const override;
};

} // namespace smarthome
