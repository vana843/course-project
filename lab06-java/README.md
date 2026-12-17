# ЛР 6, часть 2 — «Умный дом»: статический полиморфизм (Java)

Продолжение ЛР 5: перегрузка методов, обобщённые (generic) методы и классы
с ограничением типа. В Java нет перегрузки операторов и friend — в отчёте
объясняется, чем они заменены.

| Требование | Где в коде |
|---|---|
| Перегрузка методов | `Zone.findDevice(long)` — по инвентарному номеру, `Zone.findDevice(String)` — по названию; разрешение при компиляции по типу аргумента |
| «Арифметика» вместо операторов | `Money`: `plus()` (аналог `+`), `plusAssign()` (аналог `+=`), `times(int)` (аналог `*`), `compareTo()` из `Comparable` (аналог `operator<=>`) — перегрузка операторов в Java отсутствует |
| Аналог friend | поле `Money.kopecks` без модификатора (package-private); `MoneyPrinter` из того же пакета читает его напрямую |
| Аналог operator<< | `Money.toString()` (стандартный путь печати) и `BaseDevice.toString()` → виртуальный `describe()`: `println(device)` печатает настоящий тип |
| Обобщённый метод | `Statistics.<T extends Number> percent(T, T)`; вызов со `String` не компилируется — граница типа = аналог концепта |
| Обобщённый класс | `Catalog<T extends BaseDevice>`; используется с `Catalog<Lamp>`, `Catalog<MotionSensor>`, `Catalog<BaseDevice>` |
| Обобщённый метод класса | `Catalog<T>.takeAll<U extends T>(Catalog<U>)` — забрать устройства из каталога наследников |
| Исключения (из ЛР 5) | перехват от частного к общему: `DeviceOffException` (checked) → `BrightnessRangeException` (unchecked) |

## Сборка и запуск

```bat
javac -encoding UTF-8 *.java
java -Dfile.encoding=UTF-8 Main
```

JDK 17+ (используется pattern matching `instanceof Switchable switchable`).
