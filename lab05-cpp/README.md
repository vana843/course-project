# ЛР 5, часть 1 — «Умный дом»: полиморфизм (C++)

Продолжение ЛР 4: интерфейсы, множественное наследование, раннее и позднее
связывание, `dynamic_cast`, конфигурирование объекта поведения, исключения.

| Требование | Где в коде |
|---|---|
| Интерфейс (маска I*) | `iswitchable.hpp` — `ISwitchable`: только чисто виртуальные методы + виртуальный деструктор, полей нет |
| Интерфейс реализуют ≥2 классов | `Lamp`, `Thermostat` (`: public BaseDevice, public ISwitchable`) |
| Множественное наследование | абстрактный класс `BaseDevice` + интерфейс `ISwitchable` |
| Раннее связывание | `Kind()` — невиртуальный; у `Lamp` скрывает версию базы: через `BaseDevice*` — «устройство», через `Lamp*` — «лампа» |
| Позднее связывание | `Describe()` — виртуальный, версия по настоящему типу объекта |
| `dynamic_cast` | `TrySwitchOn(BaseDevice&)` и `Zone::ExecuteTurnOnAll()`: включается только `ISwitchable`, датчик — нет |
| Конфигурирование | объект поведения `IBrightnessPolicy` (Экономичный/Стандартный/Максимальный): лампа хранит его в `std::unique_ptr`; статическое — в конструкторе, динамическое — `SetPolicy()` |
| Исключения | `exceptions.hpp`: `ValueRangeError` (logic_error), `DeviceOffError`, `ZoneCapacityError`, `DuplicateDeviceError`, `ZoneInactiveError` (runtime_error); `Lamp::SetBrightness`, `Thermostat::SetTarget`, `Zone::AddDevice`, `Zone::ExecuteTurnOnAll` бросают; `main` перехватывает от частного к общему по `const&` |
| `noexcept` | деструкторы и перемещающие операции |

## Сборка и запуск

**Visual Studio:** `lab05.sln` → x64/Debug → Ctrl+F5

```bat
cl /std:c++17 /W4 /EHsc /utf-8 device_log.cpp base_device.cpp lamp.cpp motion_sensor.cpp thermostat.cpp zone.cpp house.cpp main.cpp
lab05.exe
```
