import java.io.IOException;

/**
 * Демонстрационная программа ЛР 3 (часть 1): «Умный дом» на Java.
 *
 * Тот же фрагмент сценария, что и в ЛР 2 (C++): композиция (дом создаёт зоны),
 * агрегация (лампы приходят снаружи), срабатывание проверок правил.
 * Дополнительно — три демонстрации работы памяти в Java:
 *   1. ссылки и копии;
 *   2. освобождение ресурса без деструктора (AutoCloseable + try-with-resources);
 *   3. сборщик мусора.
 */
public class Main {

    public static void main(String[] args) throws Exception {
        System.out.println("========== ЛР 3, ЧАСТЬ 1: «УМНЫЙ ДОМ» НА JAVA ==========\n");

        // Независимые лампы (объекты агрегации) — создаются снаружи зон
        System.out.println("--- Создание независимых ламп ---\n");
        Lamp livingLamp  = new Lamp(101, "Основной свет гостиной", 70);
        Lamp kitchenLamp = new Lamp(102, "Потолочный свет кухни", 40);
        Lamp hallLamp    = new Lamp(103, "Свет в прихожей", 30);
        Lamp balconyLamp = new Lamp(104, "Лампа на балконе", 60);
        Lamp deskLamp    = new Lamp(301, "Настольная лампа", 55);
        Lamp badLamp     = new Lamp(999, "Лампа с недопустимой яркостью", 150); // правило сработает

        System.out.println("\n--- Начальное состояние ламп (переопределённый toString) ---");
        System.out.println(livingLamp);
        System.out.println(kitchenLamp);
        System.out.println(hallLamp);
        System.out.println(balconyLamp);
        System.out.println(deskLamp);
        System.out.println(badLamp);

        // Проверка правил лампы
        System.out.println("\n--- Проверка правил: яркость и включение/выключение ---");
        livingLamp.turnOn();
        livingLamp.setBrightness(85);   // OK
        livingLamp.setBrightness(150);  // вне диапазона -> отказ
        livingLamp.turnOff();
        livingLamp.setBrightness(20);   // лампа выключена -> отказ
        livingLamp.turnOn();            // восстанавливается яркость 85

        demoReferencesAndCopies(livingLamp);
        demoHouse(livingLamp, kitchenLamp, hallLamp, balconyLamp, deskLamp);
        demoTryWithResources();
        demoGarbageCollector();

        System.out.println("\n========== КОНЕЦ ДЕМОНСТРАЦИИ ==========");
        System.out.println("(Оставшиеся объекты уничтожит сборщик мусора — когда именно, заранее");
        System.out.println(" неизвестно. В C++ (ЛР 2) всё уничтожалось детерминированно: на выходе из блока.)");
    }

    /**
     * Демонстрация 1: ссылки и копии.
     * Присваиваем объект второй переменной, меняем через неё — и видим,
     * что изменился и «первый» объект: обе переменные ссылаются на ОДИН объект.
     * Для контраста создаём настоящую копию — она меняется независимо.
     */
    private static void demoReferencesAndCopies(Lamp livingLamp) {
        System.out.println("\n--- Демонстрация 1: ссылки и копии ---");

        System.out.println("Присваиваем второй переменной ССЫЛКУ на тот же объект:");
        Lamp sameLamp = livingLamp;
        System.out.println("sameLamp == livingLamp: " + (sameLamp == livingLamp));
        sameLamp.setBrightness(95);
        System.out.println("Изменили яркость через sameLamp, печатаем livingLamp:");
        System.out.println(livingLamp); // ярко 95 — изменился «первый» объект

        System.out.println("\nТеперь создаём настоящую КОПИЮ и меняем её:");
        Lamp copy = new Lamp(livingLamp);
        copy.setBrightness(10);
        System.out.println("Оригинал после изменения копии:");
        System.out.println(livingLamp); // по-прежнему 95 — копия независима
    }

    /**
     * Композиция (дом сам создаёт зоны) + агрегация (лампы передаются готовыми)
     * + проверки правил ёмкости зоны и автоматики.
     */
    private static void demoHouse(Lamp livingLamp, Lamp kitchenLamp,
                                  Lamp hallLamp, Lamp balconyLamp, Lamp deskLamp) {
        System.out.println("\n--- Дом: композиция (дом создаёт зоны сам) + агрегация (лампы снаружи) ---");
        House house = new House("Коттедж на холме");

        house.addZone("Гостиная");
        house.addZone("Кухня");
        house.addZone("Прихожая");

        Zone living  = house.findZone("Гостиная").orElseThrow();
        Zone kitchen = house.findZone("Кухня").orElseThrow();
        Zone hall    = house.findZone("Прихожая").orElseThrow();

        // Агрегация: передаём уже существующие лампы
        living.addLamp(livingLamp);
        living.addLamp(deskLamp);

        kitchen.addLamp(kitchenLamp);

        hall.addLamp(hallLamp);
        hall.addLamp(balconyLamp);

        System.out.println("\n--- Проверка правил: ёмкость зоны и дубликаты ---");
        hall.addLamp(kitchenLamp);  // 3-я лампа — OK; одна лампа может числиться в двух зонах
        hall.addLamp(livingLamp);   // 4-я лампа — OK (максимум 4)
        hall.addLamp(deskLamp);     // 5-я -> отказ (зона заполнена)
        living.addLamp(livingLamp); // дубликат в той же зоне -> отказ

        System.out.println("\n--- Состояние дома (доступ через объект-целое) ---");
        house.printInfo();

        // Поиск устройства в зоне (Optional вместо nullptr из ЛР 2)
        System.out.println("--- Поиск лампы в зоне ---");
        living.findLampById(101).ifPresent(lamp -> lamp.setBrightness(40));
        if (living.findLampById(404).isEmpty()) {
            System.out.println("[Зона] Лампа id=404 не найдена — проверка корректно обработана");
        }

        // Автоматика
        System.out.println("\n--- Автоматика при АКТИВНОЙ зоне ---");
        living.executeTurnOnAll();

        System.out.println("\n--- Отключение зоны и попытка автоматики ---");
        living.setActive(false);
        living.executeTurnOnAll(); // должна быть отклонена

        System.out.println("\n--- Конец метода: дом и зоны стали недостижимы ---");
        System.out.println("(Сообщений об уничтожении НЕТ: за объектами следит сборщик мусора.");
        System.out.println(" В ЛР 2 деструкторы зон сработали бы прямо на выходе из блока.)");
    }

    /**
     * Демонстрация 2: освобождение ресурса без деструктора.
     * EventLog реализует AutoCloseable; try-with-resources вызывает close()
     * при выходе из блока — даже когда из блока вылетает исключение.
     */
    private static void demoTryWithResources() {
        System.out.println("\n--- Демонстрация 2: освобождение ресурса (try-with-resources) ---");
        try (EventLog log = new EventLog("events.txt")) {
            log.log("Дом создан");
            log.log("Сценарий «Вечерний свет» выполнен");
            throw new IllegalStateException("имитация сбоя датчика");
        } catch (IOException e) {
            System.out.println("[Main] IOException перехвачен: " + e.getMessage());
        } catch (IllegalStateException e) {
            System.out.println("[Main] Исключение перехвачено: " + e.getMessage());
        }
        System.out.println("[Main] Обратите внимание: close() выполнен ДО перехвата исключения —");
        System.out.println("[Main] ресурс освобождён при выходе из блока в любом случае.");
    }

    /**
     * Демонстрация 3: сборщик мусора.
     * Объект, на который не осталось ссылок, уничтожается не при выходе из
     * блока, а после сборки мусора. Сравните с пунктом 4 ЛР 2: там деструктор
     * срабатывал ровно на закрывающей фигурной скобке.
     */
    private static void demoGarbageCollector() throws InterruptedException {
        System.out.println("\n--- Демонстрация 3: сборщик мусора ---");

        createGarbageHouse();

        System.out.println("[Main] Метод завершился, ссылок на «Временный дом» больше нет...");
        System.out.println("[Main] ...но сообщений об уничтожении НЕТ: объект ещё жив, ждём сборщик.");
        System.gc();
        Thread.sleep(200);
        System.out.println("[Main] После System.gc(): сообщение об уничтожении появилось только сейчас.");
    }

    /** Создаёт дом и «бросает» его: после выхода из метода ссылок не остаётся. */
    private static void createGarbageHouse() {
        House temp = new House("Временный дом");
        temp.addZone("Чердак");
        // здесь метод завершается — дом становится мусором
    }
}
