import java.util.ArrayList;
import java.util.Arrays;
import java.util.Comparator;
import java.util.LinkedList;
import java.util.List;
import java.util.TreeMap;

// Демонстрационная программа ЛР 7 (часть 2): контейнеры и Stream API на Java
public class Main {

    // ЛР 7: обобщённых лямбд в Java НЕТ — у лямбды один конкретный тип
    // параметра. Вместо неё пишут обобщённый МЕТОД: он работает с любой
    // коллекцией, как обобщённая лямбда [](const auto& container) в C++.
    static <T> void printAll(Iterable<T> items) {
        for (T item : items) {
            System.out.print(item + "; ");
        }
        System.out.println();
    }

    // порог тревоги: поле объекта лямбда видит ИЗМЕНЕНИЕ (аналог захвата по ссылке);
    // локальную переменную менять нельзя — она «эффективно финальная»
    static class Threshold {
        int minutes;
    }

    public static void main(String[] args) {
        System.out.println("========== ЛР 7, ЧАСТЬ 2: КОЛЛЕКЦИИ И STREAM API (Java) ==========\n");

        // ============================================================
        // 1. КОЛЛЕКЦИИ
        // ============================================================
        System.out.println("--- массив T[] (аналог std::array): тариф за час по режимам ---");
        Money[] hourlyRate = { new Money(0, 5), new Money(0, 10), new Money(0, 20) };
        for (int i = 0; i < hourlyRate.length; i++) {
            System.out.println("  режим " + i + ": " + hourlyRate[i] + " в час");
        }

        System.out.println("\n--- ArrayList: склад устройств (базовый + производные классы) ---");
        // коллекции Java хранят ССЫЛКИ, поэтому лампа, датчик и термостат
        // кладутся в List<BaseDevice> напрямую, без умных указателей
        List<BaseDevice> storage = new ArrayList<>();
        storage.add(new Lamp("Свет в гостиной", new StandardBrightness()));
        storage.add(new MotionSensor("Датчик движения в прихожей"));
        storage.add(new Thermostat("Термостат в спальне"));
        storage.add(new Lamp("Ночник на кухне", new EcoBrightness()));
        storage.forEach(device -> System.out.println("  " + device.describe()));

        System.out.println("\n--- LinkedList: очередь заявок в сервис ---");
        // заявки добавляются в конец, забираются из СЕРЕДИНЫ
        LinkedList<String> serviceQueue = new LinkedList<>(
                List.of("Свет в гостиной", "Термостат в спальне",
                        "Датчик движения в прихожей", "Ночник на кухне"));
        printAll(serviceQueue);

        System.out.println("\n--- TreeMap: счётчик часов работы (обход по алфавиту) ---");
        TreeMap<String, Integer> workHours = new TreeMap<>();
        workHours.put("Термостат в спальне", 720);
        workHours.put("Свет в гостиной", 180);
        workHours.put("Ночник на кухне", 3000);
        // нет ключа — положить, есть — сложить (аналог debts["Сидорова"] += ...)
        workHours.merge("Датчик движения в прихожей", 24, Integer::sum);
        workHours.merge("Ночник на кухне", 500, Integer::sum);
        workHours.forEach((name, hours) -> System.out.println("  " + name + ": " + hours + " ч"));

        // ============================================================
        // 2. АЛГОРИТМЫ: методы коллекций + Stream API
        // ============================================================
        System.out.println("\n--- list.sort: склад по имени (сравнение — лямбда) ---");
        storage.sort(Comparator.comparing(BaseDevice::getName));
        storage.forEach(device -> System.out.println("  " + device.getName()));

        System.out.println("\n--- stream().filter(...).findFirst(): найти датчик ---");
        storage.stream()
                .filter(device -> device.getName().startsWith("Датчик"))
                .findFirst()
                .ifPresent(device -> System.out.println("  найдено: " + device.describe()));

        System.out.println("\n--- Collections.max: самый свежий инвентарный номер ---");
        BaseDevice newest = new ArrayList<>(storage).stream()
                .max(Comparator.comparingLong(BaseDevice::getId))
                .orElseThrow();
        System.out.println("  последним зарегистрировано: \"" + newest.getName() + "\" (#"
                + newest.getId() + ")");

        System.out.println("\n--- Журнал срабатываний датчиков ---");
        List<Trigger> triggers = new ArrayList<>(List.of(
                new Trigger("Датчик движения в прихожей", 5, false),
                new Trigger("Датчик движения в прихожей", 70, true),
                new Trigger("Датчик в кладовке", 40, false),
                new Trigger("Датчик движения в прихожей", 120, false)));
        triggers.forEach(t -> System.out.println("  " + t.sensorName() + " ("
                + t.minutesAgo() + " мин назад, " + (t.handled() ? "обработано" : "не обработано") + ")"));

        System.out.println("\n--- stream().min/max: давнее и свежее срабатывание ---");
        Trigger oldest = triggers.stream()
                .max(Comparator.comparingInt(Trigger::minutesAgo)).orElseThrow();
        Trigger freshest = triggers.stream()
                .min(Comparator.comparingInt(Trigger::minutesAgo)).orElseThrow();
        System.out.println("  давнее всего сработал: " + oldest.sensorName() + " ("
                + oldest.minutesAgo() + " мин назад)");
        System.out.println("  только что:            " + freshest.sensorName() + " ("
                + freshest.minutesAgo() + " мин назад)");

        System.out.println("\n--- stream().filter(...).toList(): необработанные отдельно ---");
        List<Trigger> unhandled = triggers.stream()
                .filter(t -> !t.handled())
                .toList();
        System.out.println("  необработанных: " + unhandled.size());

        System.out.println("\n--- new ArrayList<>(...): полная копия журнала ---");
        List<Trigger> archive = new ArrayList<>(triggers);
        System.out.println("  в архиве: " + archive.size() + " записей");

        System.out.println("\n--- removeIf: убрать обработанные из журнала ---");
        triggers.removeIf(Trigger::handled); // ссылка на метод = лямбда t -> t.handled()
        System.out.println("  осталось: " + triggers.size());

        System.out.println("\n--- List.indexOf + remove: заявка закрыта ---");
        int index = serviceQueue.indexOf("Термостат в спальне"); // indexOf = find по equals
        if (index >= 0) {
            System.out.println("  готово: \"" + serviceQueue.get(index) + "\" покидает очередь");
            serviceQueue.remove(index); // индекс используется только ДО remove
        }
        System.out.print("  очередь теперь: ");
        printAll(serviceQueue);

        // новая заявка встаёт в КОНЕЦ очереди
        serviceQueue.addLast("Аварийное освещение");
        System.out.print("  новая заявка в конце: ");
        printAll(serviceQueue);

        serviceQueue.sort(String::compareTo);
        System.out.print("  после sort(): ");
        printAll(serviceQueue);

        System.out.println("\n--- stream().anyMatch: есть ли срабатывание старше суток ---");
        boolean callNeeded = triggers.stream().anyMatch(t -> t.minutesAgo() > 24 * 60);
        System.out.println("  вызывать владельца: " + (callNeeded ? "да" : "нет"));

        System.out.println("\n--- stream().filter | map (ленивая цепочка, как std::views) ---");
        List<String> staleSensorNames = triggers.stream()
                .filter(t -> t.minutesAgo() > 30)
                .map(Trigger::sensorName)
                .toList();
        System.out.print("  тревожные датчики: ");
        printAll(staleSensorNames);

        System.out.println("\n--- stream().map: смета за свет (тариф * часы) ---");
        List<Money> bills = workHours.values().stream()
                .map(hours -> hourlyRate[1].times(hours)) // Money.times = «умножение»
                .toList();
        System.out.print("  по устройствам: ");
        printAll(bills);

        // total: reduce вместо ручного цикла; subList — аналог std::span.first(2)
        Money grandTotal = bills.stream().reduce(new Money(0, 0), Money::plus);
        Money partTotal = bills.subList(0, 2).stream().reduce(new Money(0, 0), Money::plus);
        Money hourTotal = Arrays.stream(hourlyRate).reduce(new Money(0, 0), Money::plus);
        System.out.println("  итого по всем: " + grandTotal);
        System.out.println("  первые два (subList): " + partTotal);
        System.out.println("  час в 3 режимах (массив): " + hourTotal);

        // ============================================================
        // 3. sealed interface + record + switch: аналог std::variant
        // ============================================================
        System.out.println("\n--- sealed interface Command: команды умному дому ---");
        List<Command> commands = List.of(
                new RemoteCommand(3),
                new VoiceCommand("включи свет"),
                new SensorCommand("Датчик движения в прихожей"));
        for (Command command : commands) {
            // sealed перечисляет все варианты, компилятор проверяет,
            // что switch обработал каждый — как std::visit
            String line = switch (command) {
                case RemoteCommand remote -> "с пультом, кнопка " + remote.buttonCode();
                case VoiceCommand voice -> "голосом: \"" + voice.phrase() + "\"";
                case SensorCommand sensor -> "по датчику: \"" + sensor.sensorName() + "\"";
            };
            System.out.println("  " + line);
        }

        // ============================================================
        // 5. ЗАХВАТ: только «эффективно финальные» переменные
        // ============================================================
        System.out.println("\n--- Захват: лямбда видит изменение ПОЛЯ объекта ---");
        // Локальную переменную изменить после создания лямбды НЕЛЬЗЯ:
        // int alertLimit = 60;
        // java.util.function.Predicate<Trigger> byLimit = t -> t.minutesAgo() > alertLimit;
        // alertLimit = 30; // ОШИБКА КОМПИЛЯЦИИ: переменная должна быть effectively final
        // (текст ошибки компилятора — в отчёте)

        // а ПОЛЕ объекта менять можно: лямбда захватила ссылку на объект
        Threshold threshold = new Threshold();
        threshold.minutes = 60;
        long before = triggers.stream().filter(t -> t.minutesAgo() > threshold.minutes).count();
        threshold.minutes = 30; // лямбда увидит новое значение
        long after = triggers.stream().filter(t -> t.minutesAgo() > threshold.minutes).count();
        System.out.println("  порог 60: " + before + " тревожных");
        System.out.println("  порог 30 (поле изменено): " + after + " тревожных");

        // ============================================================
        // 6. Function В ПОЛЕ: политика реакции
        // ============================================================
        System.out.println("\n--- Function в поле: реакция автоматизации ---");
        AlertCenter center = new AlertCenter();
        center.addTrigger(new Trigger("Датчик движения в прихожей", 5, false));
        center.addTrigger(new Trigger("Датчик в кладовке", 120, false));

        // поведение задаётся лямбдой прямо на месте
        center.setReaction(t -> "уведомление: " + t.sensorName());
        center.getTriggers().forEach(t -> System.out.println("  " + center.react(t)));

        // поведение заменяется другой лямбдой — класс не менялся
        center.setReaction(t -> t.minutesAgo() > 60
                ? "СРОЧНО: " + t.sensorName() + " — звонок владельцу"
                : "в журнал: " + t.sensorName());
        System.out.println("  после смены поведения:");
        center.getTriggers().forEach(t -> System.out.println("  " + center.react(t)));

        System.out.println("  срабатываний старше порога (" + center.countStale() + ") — тревога: "
                + (center.needsAlert() ? "да" : "нет"));

        // ============================================================
        // 7. ОБОБЩЁННЫЙ МЕТОД вместо обобщённой лямбды
        // ============================================================
        System.out.println("\n--- Обобщённый метод printAll: разные коллекции ---");
        printAll(bills);        // List<Money>
        printAll(serviceQueue); // LinkedList<String>

        System.out.println("\n========== КОНЕЦ ==========");
        System.out.println("(В Java нет обобщённых лямбд — вместо них обобщённые методы;");
        System.out.println(" лямбда захватывает только «эффективно финальные» переменные —");
        System.out.println(" изменяемое состояние передают через поле объекта.)");
    }
}
