# ЛР 4, часть 1 — «Умный дом»: наследование (C++)

Иерархия классов: абстрактный базовый класс `BaseDevice` и наследники `Lamp`,
`MotionSensor final`. Продемонстрированы: protected-члены, порядок конструкторов
и деструкторов, виртуальный деструктор, поверхностная/глубокая копия
(`Clone()`), переопределение с вызовом версии базы и без, `std::string`, `this`
(самоприсваивание, возврат `*this`, передача `*this` другому объекту),
статические поле и метод (генератор инвентарных номеров), полиморфизм через
`std::vector<std::unique_ptr<BaseDevice>>`.

| Файл | Назначение |
|---|---|
| `base_device.hpp/.cpp` | абстрактный класс: protected-поля, чисто виртуальный `GetStateLine()`, `Clone()`, правило пяти |
| `lamp.hpp/.cpp` | наследник; `Describe()` дополняет версию базы |
| `motion_sensor.hpp/.cpp` | наследник `final`; `Describe()` заменяет версию базы полностью |
| `device_log.hpp/.cpp` | журнал устройства — вложенный объект для демонстрации копий |
| `main.cpp` | демонстрационная программа |
| `lab04.sln`, `lab04.vcxproj` | проект Visual Studio (C++17, W4, /utf-8) |

## Сборка и запуск из командной строки

### MSVC (из «x64 Native Tools Command Prompt for VS»)

```bat
cl /std:c++17 /W4 /EHsc /utf-8 device_log.cpp base_device.cpp lamp.cpp motion_sensor.cpp main.cpp
lab04.exe
```

### MinGW g++

```bash
g++ -std=c++17 -Wall -Wextra -o lab04 main.cpp base_device.cpp device_log.cpp lamp.cpp motion_sensor.cpp
./lab04
```

Кириллица: программа сама выполняет `chcp 65001`; при перенаправлении вывода
в файл сначала выполните `chcp 65001`.
