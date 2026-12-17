#pragma once

#include <string>
#include <vector>

namespace smarthome
{

// Журнал событий устройства.
// Копирование по умолчанию копирует все записи (поверхностно - безопасно,
// так как внутри вектор строк). Для демонстрации общей ссылки используется
// копирование BaseDevice целиком (см. BaseDevice).
class DeviceLog
{
public:
    DeviceLog() = default;
    explicit DeviceLog(const DeviceLog& other);

    void add(std::string entry);
    void printAll(const std::string& deviceName) const;
    [[nodiscard]] std::size_t size() const;

private:
    std::vector<std::string> m_entries;
};

} // namespace smarthome
