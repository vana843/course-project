#pragma once

#include <string>

namespace smarthome
{

// Показание датчика: пара «значение + момент времени» (из описания области).
struct Reading
{
    std::string value{};
    std::string timestamp{};
};

} // namespace smarthome
