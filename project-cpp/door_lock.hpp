#pragma once

#include "base_device.hpp"

#include <string_view>

namespace smarthome
{

// Дверной замок — исполнитель. Блокировка — не критичное действие,
// выполняется сразу. Разблокировка — КРИТИЧНОЕ: требует подтверждения,
// без него — отказ. Замок нельзя разблокировать при отключённой зоне
// (это правило проверяет контроллер).
class DoorLock final : public BaseDevice
{
private:
    bool m_locked{ true };

public:
    explicit DoorLock(std::string_view name);

    void Lock();                            // выполняется сразу
    void Unlock(bool confirmed);            // подтверждение обязательно

    [[nodiscard]] bool IsLocked() const noexcept { return m_locked; }

    [[nodiscard]] std::string Describe() const override;
    [[nodiscard]] std::string GetStateLine() const override;
};

} // namespace smarthome
