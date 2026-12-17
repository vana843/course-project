# ЛР 6, часть 1 — «Умный дом»: статический полиморфизм (C++)

Продолжение ЛР 5: перегрузка функций, перегрузка операторов, дружественные
функции, шаблонные функции и шаблонные классы с ограничениями (концепты),
C++20.

| Требование | Где в коде |
|---|---|
| Перегрузка функций | `Zone::FindDevice(std::uint64_t)` — по инвентарному номеру, `Zone::FindDevice(std::string_view)` — по названию; `money.hpp` — `operator*` в двух вариантах (`Money*int` и `int*Money`) |
| Перегрузка операторов: составное присваивание | `Money::operator+=` — метод класса |
| Бинарный оператор | `operator+(Money, Money)` — свободная функция-друг, выражена через `+=` |
| Оператор умножения на число | `operator*(Money, int)` и `operator*(int, Money)` — друзья |
| Сравнения | `Money::operator<=> = default` — C++20: сразу все шесть (`==`, `!=`, `<`, `<=`, `>`, `>=`) |
| Дружественный оператор вывода | `friend operator<<` в `Money`: левый операнд — поток, копейки закрытые |
| operator<< без friend | `operator<<(ostream&, const BaseDevice&)` — свободная функция, не друг: пользуется открытым виртуальным `Describe()` (позднее связывание печатает настоящий тип) |
| Шаблонная функция с концептом | `statistics.hpp`: `concept Numeric = std::integral<T> \|\| std::floating_point<T>`, `Percent(T part, T whole)`; вызов с `std::string` не компилируется |
| Шаблонный класс | `catalog.hpp`: `Catalog<T> requires std::derived_from<T, BaseDevice>`; используется с `Catalog<Lamp>`, `Catalog<MotionSensor>`, `Catalog<BaseDevice>` |
| Шаблонный метод класса | `Catalog<T>::TakeAll<U>() requires std::derived_from<U, T>` — забрать устройства из каталога наследников |
| Исключения (из ЛР 5) | перехват от частного к общему по `const&`: `DeviceOffError` → `ValueRangeError` |

## Сборка и запуск

**Visual Studio:** `lab06.sln` → x64/Debug → Ctrl+F5

```bat
cl /std:c++20 /W4 /EHsc /utf-8 device_log.cpp base_device.cpp lamp.cpp motion_sensor.cpp thermostat.cpp zone.cpp house.cpp main.cpp
lab06.exe
```

Требуется компилятор с поддержкой **C++20** (концепты, `std::derived_from`,
`operator<=> = default`).
