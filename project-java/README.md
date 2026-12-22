# Система «Умный дом» (Java)

Курсовой проект по дисциплине «Объектно-ориентированное программирование»
(зеркало C++-версии). Консольное приложение: дом → зоны → устройства (лампы,
термостаты, датчики движения, дверные замки), сценарии автоматизации
«если …, то …» с приоритетами (sealed-аналог через enum + Controller),
главный цикл (опрос датчиков → проверка условий → команды исполнителям) и
неизменяемый журнал событий. Состояние хранится в памяти.

Ключевые классы: `House`, `Zone`, `BaseDevice` → `Sensor`/`Lamp`/`Thermostat`/
`DoorLock`, `Reading`, `Journal`/`Event`/`EventType`, `Scenario`/`ScenarioState`,
`Controller`, `Money` (методы вместо операторов), `Catalog<T extends BaseDevice>`,
`Statistics.<T extends Number> percent`.

## Сборка и запуск

```bat
javac -encoding UTF-8 *.java
java -Dstdout.encoding=UTF-8 -Dstderr.encoding=UTF-8 Main
```

JDK 21 (pattern matching в `switch`, record).
