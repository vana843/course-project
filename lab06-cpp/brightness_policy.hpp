#pragma once

#include <string>

namespace smarthome
{

// Объект поведения (п. 6 задания): правило выбора яркости при включении лампы.
// Интерфейс: реализации меняют поведение лампы, не меняя сам класс Lamp.
class IBrightnessPolicy
{
public:
    virtual ~IBrightnessPolicy() = default;

    [[nodiscard]] virtual int TargetBrightness() const = 0;
    [[nodiscard]] virtual std::string Name() const = 0;
};

// Реализация 1: экономичный режим
class EcoBrightnessPolicy final : public IBrightnessPolicy
{
public:
    [[nodiscard]] int TargetBrightness() const override { return 30; }
    [[nodiscard]] std::string Name() const override { return "Экономичный режим"; }
};

// Реализация 2: стандартный режим
class StandardBrightnessPolicy final : public IBrightnessPolicy
{
public:
    [[nodiscard]] int TargetBrightness() const override { return 60; }
    [[nodiscard]] std::string Name() const override { return "Стандартный режим"; }
};

// Реализация 3: максимальная яркость
class BrightBrightnessPolicy final : public IBrightnessPolicy
{
public:
    [[nodiscard]] int TargetBrightness() const override { return 100; }
    [[nodiscard]] std::string Name() const override { return "Максимальный режим"; }
};

} // namespace smarthome
