# Система «Умный дом» (C++)

Курсовой проект по дисциплине «Объектно-ориентированное программирование».
Консольное приложение: дом → зоны → устройства (лампы, термостаты, датчики
движения, дверные замки), сценарии автоматизации «если …, то …» с приоритетами,
главный цикл (опрос датчиков → проверка условий → команды исполнителям) и
неизменяемый журнал событий. Состояние хранится в памяти (по описанию области —
в памяти или файле).

Ключевые классы: `House`, `Zone`, `BaseDevice` → `Sensor`/`Actuator`-ветки
(`Lamp`, `Thermostat`, `DoorLock`, `MotionSensor`), `Reading`, `Event`/`Journal`,
`Scenario`, `Controller`, `Money` (перегрузка операторов), `Catalog` (шаблон),
`Statistics` (шаблонная функция с концептом). Жизненные циклы: `DeviceStatus`,
`ScenarioState`.

## Сборка и запуск

**Visual Studio:** `project.sln` → x64/Debug → Ctrl+F5 (меню в консоли).

Командная строка:

```bat
cl /std:c++20 /W4 /EHsc /utf-8 device_log.cpp base_device.cpp sensor.cpp motion_sensor.cpp door_lock.cpp lamp.cpp thermostat.cpp zone.cpp house.cpp journal.cpp scenario.cpp controller.cpp main.cpp
project.exe
```

Требуется компилятор C++20 (concepts, `std::ranges`, `std::views`).
