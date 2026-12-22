import java.util.Scanner;

// Курсовой проект: консольное меню владельца дома.
// Основной сценарий: регистрация дома и зон -> добавление устройств ->
// создание сценариев с приоритетами -> главный цикл автоматики ->
// ручные команды и журнал.
public class Main {

    private static final Scanner IN = new Scanner(System.in);

    private static String askLine(String prompt) {
        System.out.print(prompt);
        if (!IN.hasNextLine()) {          // конец ввода — корректный выход
            return "0";
        }
        return IN.nextLine().trim();
    }

    private static int askInt(String prompt) {
        while (true) {
            String line = askLine(prompt);
            try {
                return Integer.parseInt(line);
            } catch (NumberFormatException e) {
                if (!IN.hasNextLine()) {  // ввод закончился — не зацикливаемся
                    return 0;
                }
                System.out.println("  введите число");
            }
        }
    }

    public static void main(String[] args) {
        System.out.println("========== КУРСОВОЙ ПРОЕКТ: СИСТЕМА «УМНЫЙ ДОМ» ==========\n");

        // Основной сценарий, шаг 1: регистрация дома и разбиение на зоны.
        // Если сохранение есть — состояние восстанавливается из файла.
        House house = new House("Коттедж на холме");
        Journal journal = new Journal();
        Controller controller = new Controller(house, journal);

        final String saveFile = "smart_home.txt";
        if (!controller.load(saveFile)) {
            house.addZone("Гостиная");
            house.addZone("Прихожая");
            System.out.println("Новая регистрация: дом и зоны созданы. Устройств пока нет —");
            System.out.println("добавьте их через пункт 2 меню, затем создайте сценарии (пункт 4).");
            System.out.println("При выходе состояние сохранится в " + saveFile
                    + " и восстановится при следующем запуске.");
        }

        while (true) {
            System.out.println("\n========== МЕНЮ ==========");
            System.out.println(" 1 — статус зон");
            System.out.println(" 2 — добавить устройство");
            System.out.println(" 3 — ручная команда устройству");
            System.out.println(" 4 — создать сценарий автоматизации");
            System.out.println(" 5 — жизненный цикл устройства (вкл/выкл/списать)");
            System.out.println(" 6 — сымитировать срабатывание датчика");
            System.out.println(" 7 — запустить тик автоматики (главный цикл)");
            System.out.println(" 8 — включить/отключить сценарий");
            System.out.println(" 9 — журнал событий");
            System.out.println("10 — сценарии и датчики");
            System.out.println("11 — сохранить состояние");
            System.out.println(" 0 — выход");

            int choice = askInt("> ");
            if (choice == 0) {
                // Автосохранение при выходе: состояние живёт между запусками
                System.out.println(controller.save(saveFile)
                        ? "Состояние сохранено в " + saveFile
                        : "Не удалось сохранить состояние!");
                break;
            }
            if (choice == 11) {
                System.out.println(controller.save(saveFile)
                        ? "Состояние сохранено в " + saveFile
                        : "Не удалось сохранить состояние!");
                continue;
            }

            try {
                switch (choice) {
                    case 1 -> house.printInfo(); // статус зон
                    case 2 -> addDeviceMenu(controller);
                    case 3 -> {
                        if (!controller.hasDevices()) {
                            System.out.println("  устройств нет — сначала добавьте их (пункт 2)");
                        } else {
                            manualCommandMenu(controller);
                        }
                    }
                    case 4 -> scenarioMenu(controller);
                    case 5 -> {
                        if (!controller.hasDevices()) {
                            System.out.println("  устройств нет — сначала добавьте их (пункт 2)");
                        } else {
                            lifecycleMenu(controller);
                        }
                    }
                    case 6 -> {
                        if (!controller.hasSensors()) {
                            System.out.println("  датчиков нет — сначала добавьте (пункт 2, тип 3)");
                        } else {
                            simulateSensorMenu(controller);
                        }
                    }
                    case 7 -> automationTickMenu(controller);
                    case 8 -> {
                        if (controller.getScenarioCount() == 0) {
                            System.out.println("  сценариев нет — сначала создайте (пункт 4)");
                        } else {
                            toggleScenarioMenu(controller);
                        }
                    }
                    case 9 -> {
                        System.out.println("=== Журнал событий (" + journal.size() + ") ===");
                        journal.printAll();
                    }
                    case 10 -> {
                        System.out.println("=== Сценарии ===");
                        controller.printScenarios();
                        System.out.println("=== Датчики ===");
                        controller.printSensors();
                    }
                    default -> System.out.println("  неизвестный пункт");
                }
            } catch (RuntimeException error) {
                System.out.println("  [ошибка] " + error.getMessage());
                journal.add(Journal.EventType.ACTION_DENIED, String.valueOf(error.getMessage()));
            }
        }

        System.out.println("\n========== ЗАВЕРШЕНИЕ РАБОТЫ ==========");
    }

    private static void addDeviceMenu(Controller controller) {
        System.out.println("  тип: 1 — лампа, 2 — термостат, 3 — датчик движения, 4 — замок");
        int type = askInt("  тип устройства: ");
        String name = askLine("  имя устройства: ");
        controller.printZones(); // показываем зоны — выбираешь номер из списка
        int zoneIndex = askInt("  номер зоны из списка: ");
        if (zoneIndex < 0 || zoneIndex >= controller.getZoneCount()) {
            System.out.println("  зоны с таким номером нет — устройство не добавлено");
            return;
        }

        switch (type) {
            case 1 -> {
                System.out.println("  режим: 1 — экономичный, 2 — стандартный, 3 — максимальный");
                int mode = askInt("  режим: ");
                BrightnessPolicy policy = mode == 1 ? new EcoBrightness()
                        : mode == 2 ? new StandardBrightness() : new EcoBrightness();
                controller.addDevice(new Lamp(name, policy), zoneIndex);
            }
            case 2 -> controller.addDevice(new Thermostat(name), zoneIndex);
            case 3 -> {
                int hold = askInt("  время удержания, с: ");
                controller.addSensor(name, MeasurementType.MOVEMENT, hold, zoneIndex);
            }
            case 4 -> controller.addDevice(new DoorLock(name), zoneIndex);
            default -> System.out.println("  неизвестный тип");
        }
    }

    private static void manualCommandMenu(Controller controller) {
        controller.printDevices(); // показываем устройства — выбираешь id из списка
        System.out.println("  действие: 1 — включить, 2 — выключить, "
                + "3 — яркость лампы, 4 — разблокировать замок");
        int action = askInt("  действие: ");
        long id = askInt("  id устройства из списка: ");
        switch (action) {
            case 1 -> controller.executeManual(id, ScenarioAction.Kind.TURN_ON, true, -1);
            case 2 -> controller.executeManual(id, ScenarioAction.Kind.TURN_OFF, true, -1);
            case 3 -> {
                int value = askInt("  яркость 0..100: ");
                controller.executeManual(id, ScenarioAction.Kind.SET_BRIGHTNESS, true, value);
            }
            case 4 -> {
                System.out.println("  критичное действие: введите подтверждение (1 — да): ");
                int confirm = askInt("  подтверждение: ");
                controller.executeManual(id, ScenarioAction.Kind.UNLOCK, confirm == 1, -1);
            }
            default -> System.out.println("  неизвестное действие");
        }
    }

    private static void scenarioMenu(Controller controller) {
        if (!controller.hasSensors()) {
            System.out.println("  датчиков пока нет — сценарий не с чем связать.");
            System.out.println("  Сначала добавьте датчик: пункт 2, тип 3 (датчик движения).");
            return;
        }
        String name = askLine("  имя сценария: ");
        if (controller.scenarioNameExists(name)) {
            System.out.println("  сценарий с таким именем уже есть — новое правило не создано.");
            System.out.println("  Посмотреть список: пункт 10, включить/отключить: пункт 8.");
            return;
        }
        int priority = askInt("  приоритет (число, выше = важнее): ");
        controller.printSensors(); // датчики с индексами — выбираешь из списка
        int sensorIndex = askInt("  датчик-триггер [индекс из списка]: ");
        if (sensorIndex < 0 || sensorIndex >= controller.getSensorCount()) {
            System.out.println("  датчика с таким индексом нет — сценарий не создан");
            return;
        }
        int fromHour = askInt("  окно расписания: с часа ");
        int toHour = askInt("  по час (не включительно): ");
        controller.addScenario(name, priority, sensorIndex, fromHour, toHour);

        while (askInt("  добавить действие? (1 — да, 0 — нет): ") == 1) {
            controller.printDevices(); // исполнители с id — выбираешь из списка
            System.out.println("  действие: 1 — включить, 2 — выключить, 3 — разблокировать замок");
            int kind = askInt("  действие: ");
            int deviceId = askInt("  id исполнителя из списка: ");
            ScenarioAction.Kind kindEnum = kind == 1 ? ScenarioAction.Kind.TURN_ON
                    : kind == 2 ? ScenarioAction.Kind.TURN_OFF : ScenarioAction.Kind.UNLOCK;
            controller.addScenarioAction(controller.getScenarioCount() - 1, kindEnum, deviceId);
        }
        if (askInt("  активировать сценарий сейчас? (1 — да): ") == 1) {
            controller.activateScenario(controller.getScenarioCount() - 1);
        }
    }

    private static void lifecycleMenu(Controller controller) {
        controller.printDevices(); // устройства с id — выбираешь из списка
        long id = askInt("  id устройства из списка: ");
        System.out.println("  действие: 1 — активировать, 2 — отключить, 3 — списать (необратимо)");
        int action = askInt("  действие: ");
        BaseDevice device = controller.findDevice(id);
        if (device == null) {
            System.out.println("  устройство #" + id + " не найдено");
            return;
        }
        switch (action) {
            case 1 -> device.activate();
            case 2 -> device.deactivate();
            case 3 -> device.decommission();
            default -> System.out.println("  неизвестное действие");
        }
    }

    private static void simulateSensorMenu(Controller controller) {
        controller.printSensors(); // датчики с индексами — выбираешь из списка
        int sensorIndex = askInt("  индекс датчика из списка: ");
        String value = askLine("  значение показания: ");
        controller.simulateSensor(sensorIndex, value);
    }

    private static void automationTickMenu(Controller controller) {
        int hour = askInt("  текущий час суток (0-23): ");
        controller.runAutomationTick(hour);
    }

    private static void toggleScenarioMenu(Controller controller) {
        controller.printScenarios(); // сценарии с номерами — выбираешь из списка
        int index = askInt("  номер сценария из списка: ");
        System.out.println("  действие: 1 — активировать, 2 — отключить");
        int action = askInt("  действие: ");
        controller.changeScenario(index, action == 1);
    }
}
