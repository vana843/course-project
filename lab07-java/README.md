# ЛР 7, часть 2 — «Умный дом»: коллекции и Stream API (Java)

Продолжение ЛР 6: ручные циклы заменяются методами коллекций и цепочками
Stream API, поведение передаётся лямбда-выражениями.

| C++ (часть 1) | Java (часть 2) | Где в коде |
|---|---|---|
| `std::array` тарифы | массив `Money[]` | `Main`: `hourlyRate` — тариф за час по трём режимам |
| `std::vector<unique_ptr<Base>>` | `List<BaseDevice>` (ArrayList) | склад устройств: лампа, датчик, термостат в одном списке — коллекции хранят ссылки, умные указатели не нужны |
| `std::list` очередь | `LinkedList<String>` | очередь заявок в сервис: добавление в конец, удаление из середины |
| `std::map` | `TreeMap<String, Integer>` | счётчик часов работы; обход по алфавиту; `merge` — «нет ключа — положить, есть — сложить» |
| `std::span` | `List.subList` | смета по первым двум устройствам |
| `min_element`/`max_element` | `stream().min()` / `max()` | давнее/свежее срабатывание (`Comparator.comparingInt`) |
| `find`, `find_if` | `indexOf`; `stream().filter(...).findFirst()` | заявка в очереди; датчик на складе; `Zone.findDevice` (обе перегрузки) |
| `copy`, `copy_if` | `new ArrayList<>(...)`; `stream().filter(...).toList()` | архив журнала; необработанные срабатывания |
| `remove`, `remove_if` + erase | `removeIf` | `Zone.removeDeviceById`; удаление обработанных записей |
| `sort` | `list.sort(Comparator)` | склад по имени; `String::compareTo` — ссылка на метод |
| `views::filter` | `stream().filter` | имена датчиков с тревожными срабатываниями (ленивая цепочка) |
| `transform`, `views::transform` | `stream().map` | смета: тариф * часы; имена датчиков |
| `any_of` | `stream().anyMatch` | срабатывание старше суток; дубликат в `Zone.addDevice` |
| `std::variant` + `std::visit` | `sealed interface Command permits ...` + `record` + `switch` (Java 21) | команда с пульта/голосом/по датчику; компилятор проверяет, что switch обработал каждый вариант |
| лямбда | лямбда-выражение | условия фильтрации, сравнения, реакции |
| `std::function` в поле | поле `Function<Trigger, String>` | `AlertCenter`: реакция задана лямбдой и заменяется другой лямбдой |
| обобщённая лямбда `auto` | обобщённый метод `<T> printAll` | обобщённых лямбд в Java нет — их заменяют обобщённые методы |
| захват по значению/по ссылке | захват «эффективно финальной» | изменить захваченную локальную переменную нельзя (ошибка компиляции); изменяемое состояние передают через поле объекта |

## Сборка и запуск

```bat
javac -encoding UTF-8 *.java
java -Dstdout.encoding=UTF-8 -Dstderr.encoding=UTF-8 Main
```

JDK 21 (используется pattern matching в `switch` по sealed-интерфейсу).
