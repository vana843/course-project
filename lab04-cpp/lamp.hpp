#pragma once

#include "base_device.hpp"

namespace smarthome
{

class MotionSensor;

// Наследник 1. Describe() ДОПОЛНЯЕТ метод базового класса (вызов BaseDevice::Describe()).
class Lamp : public BaseDevice
{
private:
    static constexpr int BRIGHTNESS_MIN = 0;
    static constexpr int BRIGHTNESS_MAX = 100;

    bool m_isOn{ false };
    int m_brightness{ 50 };
    int m_lastBrightness{ 50 };

public:
    Lamp(); // по умолчанию (делегирует конструктору с параметрами)
    Lamp(std::string_view name, int initialBrightness); // с параметрами: вызывает базу в списке инициализации

    // Правило нуля: копирование/перемещение Lamp генерируются компилятором
    // и корректно вызывают операции базового класса
    ~Lamp() override; // сообщение о порядке вызова деструкторов

    bool TurnOn();
    bool TurnOff();
    bool SetBrightness(int value);

    [[nodiscard]] std::string GetStateLine() const override;
    [[nodiscard]] std::string Describe() const override; // дополняет версию базы
    [[nodiscard]] std::unique_ptr<BaseDevice> Clone() const override;

    // this: передаём текущий объект датчику
    void PairWith(MotionSensor& sensor) const;
};

} // namespace smarthome
