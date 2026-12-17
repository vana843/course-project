# ЛР 5, часть 2 — «Умный дом»: полиморфизм (Java)

Та же иерархия на Java: интерфейс `Switchable`, множественное «наследование»
(`extends BaseDevice implements Switchable`), раннее/позднее связывание,
`instanceof`, конфигурирование объекта поведения, исключения, `finally`,
стандартный интерфейс `Comparable`.

| Требование | Где в коде |
|---|---|
| Интерфейс | `Switchable.java` (без префикса I — соглашение Java) |
| Реализуют ≥2 классов | `Lamp`, `Thermostat` (`extends BaseDevice implements Switchable`) |
| Раннее связывание в Java | все методы виртуальны; раннее дают `final`/`static`/`private`: `BaseDevice.kind()` — `final`, вызов через ссылку на базу всегда даёт версию базы |
| Позднее связывание | `describe()`/`stateLine()` — по типу объекта |
| `instanceof` | `Main`: включается только `Switchable`, датчик — нет |
| Конфигурирование | `BrightnessPolicy` (интерфейс) + `EcoBrightness`/`StandardBrightness`; `Lamp` хранит политику, `setPolicy()` — динамическая смена |
| Исключения | `DeviceOffException` (наследник `Exception` — проверяемое), `BrightnessRangeException` (наследник `RuntimeException`), `ZoneCapacityException`, `DuplicateDeviceException`, `ZoneInactiveException`; `Zone.addDevice`/`executeTurnOnAll`/`Lamp.setBrightness` бросают; в `Main` — `try/catch` + **`finally`** |
| Стандартный интерфейс | `Lamp implements Comparable<Lamp>` — сортировка ламп по имени через `Collections.sort` |

## Сборка и запуск

Нужен JDK (проверено на Temurin 21). В консоли Windows: `chcp 65001`.

```bash
javac -encoding UTF-8 *.java
java -Dstdout.encoding=UTF-8 -Dfile.encoding=UTF-8 Main
```

Или двойной клик по `run.bat`.
