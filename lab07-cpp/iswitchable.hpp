#pragma once

namespace smarthome
{

// Интерфейс (маска I*, п. 1 задания): контракт "умеет включаться и выключаться".
// Только чисто виртуальные методы и виртуальный деструктор, полей нет.
class ISwitchable
{
public:
    virtual ~ISwitchable() = default;

    virtual bool TurnOn()  = 0;
    virtual bool TurnOff() = 0;
    [[nodiscard]] virtual bool IsOn() const = 0;
};

} // namespace smarthome
