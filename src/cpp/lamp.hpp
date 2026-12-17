#pragma once

#include "base_device.hpp"

namespace smarthome
{

class MotionSensor; // прямое объявление для pairWith

// Лампа: наследник BaseDevice. Правила:
//  - яркость только в диапазоне [BRIGHTNESS_MIN..BRIGHTNESS_MAX];
//  - выключенная лампа яркость не меняет;
//  - включение восстанавливает последнюю яркость.
class Lamp : public BaseDevice
{
public:
    static constexpr int BRIGHTNESS_MIN = 0;
    static constexpr int BRIGHTNESS_MAX = 100;

    Lamp();
    Lamp(std::string_view name, int initialBrightness);
    explicit Lamp(const Lamp& other);

    [[nodiscard]] BaseDevice* deepCopy() const override;
    [[nodiscard]] std::string stateLine() const override;
    [[nodiscard]] std::string describe() const override;
    [[nodiscard]] std::string kindName() const override;

    bool turnOn();
    bool turnOff();
    bool setBrightness(int value);

    void pairWith(MotionSensor& sensor);

private:
    bool          m_isOn{false};
    int           m_brightness{50};
    int           m_lastBrightness{50};
    MotionSensor* m_pairedSensor{nullptr};
};

} // namespace smarthome
