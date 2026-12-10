#pragma once

#include <cstddef>
#include <string>
#include <vector>

namespace smarthome
{

// Журнал устройства — вложенный объект для демонстрации
// поверхностной (shared_ptr делит журнал) и глубокой (свой экземпляр) копии
class DeviceLog
{
public:
    void Add(std::string_view entry);
    void PrintAll() const;
    [[nodiscard]] std::size_t Size() const;

private:
    std::vector<std::string> m_entries;
};

} // namespace smarthome
