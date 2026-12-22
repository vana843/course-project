import java.util.ArrayList;
import java.util.Comparator;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

// Контроллер — «мозг» системы: главный цикл из описания.
// Опрашивает датчики, проверяет условия сценариев, выполняет действия
// (ручные команды и автоматика проходят одни и те же проверки) и пишет
// каждый факт в журнал. Разрешает конфликты по приоритету сценариев.
public class Controller {

    private final House house;
    private final Journal journal;
    private final List<Sensor> sensors = new ArrayList<>();          // все датчики дома
    private final List<Scenario> scenarios = new ArrayList<>();      // правила автоматизации
    private final Map<Long, String> lastReadings = new HashMap<>();  // датчик -> показание

    public Controller(House house, Journal journal) {
        this.house = house;
        this.journal = journal;
    }

    // Регистрация: датчик создаётся и сразу ставится в зону
    public Sensor addSensor(String name, MeasurementType type, int holdTimeSec, int zoneIndex) {
        Sensor sensor = new MotionSensor(name, holdTimeSec); // тип атрибутом не меняем у датчика движения
        sensors.add(sensor);
        house.getZone(zoneIndex).addDevice(sensor);
        return sensor;
    }

    public boolean hasSensors() {
        return !sensors.isEmpty();
    }

    public void addDevice(BaseDevice device, int zoneIndex) {
        house.getZone(zoneIndex).addDevice(device);
    }

    // Создание сценария: черновик -> активен
    public Scenario addScenario(String name, int priority, int sensorIndex,
                                int fromHour, int toHour) {
        Scenario scenario = new Scenario(name, priority, sensors.get(sensorIndex),
                fromHour, toHour);
        scenarios.add(scenario);
        return scenario;
    }

    public boolean scenarioNameExists(String name) {
        for (Scenario scenario : scenarios) {
            if (scenario.getName().equals(name)) {
                return true;
            }
        }
        return false;
    }

    public void addScenarioAction(int scenarioIndex, ScenarioAction.Kind kind,
                                  long targetDeviceId) {        BaseDevice device = findDevice(targetDeviceId);
        if (device == null) {
            System.out.println("  устройство #" + targetDeviceId + " не найдено");
            return;
        }
        scenarios.get(scenarioIndex).addAction(new ScenarioAction(kind, device));
    }

    public int getScenarioCount() {
        return scenarios.size();
    }

    public int getZoneCount() {
        return house.getZoneCount();
    }

    public int getSensorCount() {
        return sensors.size();
    }

    public boolean hasDevices() {
        for (int i = 0; i < house.getZoneCount(); i++) {
            if (house.getZone(i).getDeviceCount() > 0) {
                return true;
            }
        }
        return false;
    }

    public void activateScenario(int scenarioIndex) {
        scenarios.get(scenarioIndex).activate();
    }

    public void changeScenario(int scenarioIndex, boolean activate) {
        if (activate) {
            scenarios.get(scenarioIndex).activate();
        } else {
            scenarios.get(scenarioIndex).disable();
        }
    }

    // Список устройств по id (перебор зон дома)
    public BaseDevice findDevice(long deviceId) {
        for (int i = 0; i < house.getZoneCount(); i++) {
            var found = house.getZone(i).findDevice(deviceId);
            if (found.isPresent()) {
                return found.get();
            }
        }
        return null;
    }

    // Ручная команда пользователя: те же проверки, что и у действия
    // сценария; любой исход (успех/отказ) попадает в журнал.
    public void executeManual(long deviceId, ScenarioAction.Kind kind,
                              boolean confirmed, int brightness) {
        BaseDevice device = findDevice(deviceId);
        if (device == null) {
            System.out.println("  устройство #" + deviceId + " не найдено");
            return;
        }

        try {
            device.ensureOperable();                                   // статус: активно
            Zone zone = house.findDeviceZone(deviceId);
            if (kind == ScenarioAction.Kind.UNLOCK && zone != null && !zone.isActive()) {
                throw new CommandDeniedException("замок \"" + device.getName()
                        + "\" нельзя разблокировать: зона отключена");
            }

            switch (kind) {
                case TURN_ON -> executeSwitchable(device, true);
                case TURN_OFF -> executeSwitchable(device, false);
                case UNLOCK -> {
                    if (device instanceof DoorLock lock) {
                        lock.unlock(confirmed);                        // критичное действие
                    } else {
                        throw new CommandDeniedException(
                                "\"" + device.getName() + "\" — не замок");
                    }
                }
                case SET_BRIGHTNESS -> {
                    if (device instanceof Lamp lamp) {
                        try {
                            lamp.setBrightness(brightness);            // диапазон проверит лампа
                        } catch (DeviceOffException e) {               // проверяемое -> в отказ
                            throw new CommandDeniedException(e.getMessage());
                        }
                    } else {
                        throw new CommandDeniedException(
                                "\"" + device.getName() + "\" — не лампа");
                    }
                }
            }

            journal.add(Journal.EventType.USER_COMMAND,
                    "команда «" + kind.ru() + "» устройству \"" + device.getName()
                            + "\" — выполнена");
        } catch (RuntimeException error) { // BrightnessRange/CommandDenied/DeviceOff...
            System.out.println("  [отказ] " + error.getMessage());
            journal.add(Journal.EventType.ACTION_DENIED, error.getMessage());
        }
    }

    private void executeSwitchable(BaseDevice device, boolean turnOn) {
        if (device instanceof Switchable switchable) {
            if (turnOn) {
                switchable.turnOn();
            } else {
                switchable.turnOff();
            }
        } else {
            throw new CommandDeniedException("\"" + device.getName()
                    + "\" не исполнитель — команду принять нельзя");
        }
    }

    // Симуляция показания: датчик публикует пару «значение + время», журнал
    // получает событие «изменение показания».
    public void simulateSensor(int sensorIndex, String value) {
        Sensor sensor = sensors.get(sensorIndex);
        Reading reading = sensor.publishReading(value);
        lastReadings.put(sensor.getId(), value);
        System.out.println("[Sensor] \"" + sensor.getName() + "\" показание: " + reading.value()
                + " (" + reading.timestamp() + ")");
        journal.add(Journal.EventType.READING_CHANGED,
                "датчик \"" + sensor.getName() + "\": " + reading.value());
    }

    // Одна автоматическая команда с проверками (успех/отказ -> журнал)
    private boolean executeScenarioAction(ScenarioAction action, boolean confirmed) {
        BaseDevice device = action.target;
        try {
            device.ensureOperable();                                   // статус устройства
            Zone zone = house.findDeviceZone(device.getId());
            if (zone != null && !zone.isActive()) {                    // активность зоны
                throw new CommandDeniedException("зона \"" + zone.getName()
                        + "\" отключена — команды автоматики игнорируются");
            }
            if (action.kind() == ScenarioAction.Kind.UNLOCK) {
                if (device instanceof DoorLock lock) {
                    lock.unlock(confirmed);                            // критичное действие
                } else {
                    throw new CommandDeniedException(
                            "\"" + device.getName() + "\" — не замок");
                }
            } else {
                executeSwitchable(device, action.kind() == ScenarioAction.Kind.TURN_ON);
            }
            return true;
        } catch (RuntimeException error) {
            System.out.println("  [отказ] " + error.getMessage());
            journal.add(Journal.EventType.ACTION_DENIED, error.getMessage());
            return false;
        }
    }

    // Главный цикл: опрос уже сделан (показания в lastReadings); проверяем
    // условия сценариев, разрешаем конфликты по приоритету и выполняем действия.
    public void runAutomationTick(int hour) {
        if (scenarios.isEmpty()) {
            System.out.println("[Controller] сценариев пока нет — автоматике нечего проверять "
                    + "(создайте сценарий через пункт 4 меню)");
            return;
        }

        System.out.println("[Controller] проверка условий сценариев на " + hour + ":00:");

        // 1. Кандидаты: активные сценарии, чьё условие выполнено.
        //    Остальным объясняем причину пропуска — пользователь видит,
        //    почему «ничего не включилось».
        List<Scenario> firing = new ArrayList<>(scenarios.stream()
                .filter(s -> {
                    if (s.getState() != ScenarioState.ACTIVE) {
                        System.out.println("  \"" + s.getName() + "\" — пропущен: сценарий в статусе \""
                                + s.getState().ru() + "\" — сейчас не срабатывает");
                        return false;
                    }
                    if (!s.inWindow(hour)) {
                        System.out.println("  \"" + s.getName() + "\" — пропущен: сейчас "
                                + hour + ":00, а правило работает в окне "
                                + s.getFromHour() + ":00–" + s.getToHour() + ":00");
                        return false;
                    }
                    if (!lastReadings.containsKey(s.getSensor().getId())) {
                        System.out.println("  \"" + s.getName() + "\" — пропущен: у датчика \""
                                + s.getSensor().getName()
                                + "\" ещё нет показаний (дайте ему сработать через пункт 6)");
                        return false;
                    }
                    return true;
                })
                .toList());
        if (firing.isEmpty()) {
            System.out.println("[Controller] итог: ни у одного сценария не выполнено условие — "
                    + "включать ничего не требуется");
            return;
        }

        // 2. Приоритеты: сортируем по убыванию — важные срабатывают первыми
        firing.sort(Comparator.comparingInt(Scenario::getPriority).reversed());

        // 3. Выполнение с разрешением конфликтов: устройство уже затребовано
        //    более приоритетным сценарием — менее приоритетный подавляется.
        Map<Long, Scenario> claimed = new HashMap<>();
        for (Scenario scenario : firing) {
            boolean suppressed = false;
            for (ScenarioAction action : scenario.getActions()) {
                Scenario winner = claimed.get(action.target.getId());
                if (winner != null && winner.getPriority() > scenario.getPriority()) {
                    System.out.println("  [подавлен] сценарий \"" + scenario.getName()
                            + "\" — конфликт по \"" + action.target.getName()
                            + "\" с \"" + winner.getName() + "\"");
                    journal.add(Journal.EventType.ACTION_DENIED,
                            "сценарий \"" + scenario.getName() + "\" подавлен сценарием \""
                                    + winner.getName() + "\"");
                    suppressed = true;
                    break;
                }
            }
            if (suppressed) {
                continue;
            }

            // 4. Выполняем действия сценария (критичное разблокирование — с подтверждением)
            System.out.println("[Controller] сценарий \"" + scenario.getName() + "\" сработал:");
            for (ScenarioAction action : scenario.getActions()) {
                claimed.put(action.target.getId(), scenario);
                executeScenarioAction(action, /*confirmed=*/true);
            }
            journal.add(Journal.EventType.SCENARIO_TRIGGERED,
                    "сценарий \"" + scenario.getName() + "\" сработал");
            scenario.setState(ScenarioState.FIRED);  // «сработал» — отметка факта...
            scenario.setState(ScenarioState.ACTIVE); // ...и сценарий продолжает работать
        }
    }

    public void printScenarios() {
        if (scenarios.isEmpty()) {
            System.out.println("  (сценариев нет)");
            return;
        }
        for (int i = 0; i < scenarios.size(); i++) {
            Scenario scenario = scenarios.get(i);
            System.out.println("  [номер " + i + "] \"" + scenario.getName() + "\" [приоритет "
                    + scenario.getPriority() + ", " + scenario.getState().ru()
                    + ", датчик \"" + scenario.getSensor().getName() + "\"]");
            for (ScenarioAction action : scenario.getActions()) {
                System.out.println("      -> " + action.kind().ru() + " \""
                        + action.target().getName() + "\"");
            }
        }
    }

    public void printSensors() {
        for (int i = 0; i < sensors.size(); i++) {
            System.out.println("  [индекс " + i + "] \"" + sensors.get(i).getName()
                    + "\" — последнее: " + sensors.get(i).getLastReading());
        }
    }

    // Зоны с номерами: пользователь выбирает номер из показанного списка
    public void printZones() {
        house.printZones();
    }

    // Все устройства дома с id — перед вопросом «id устройства»
    public void printDevices() {
        for (int i = 0; i < house.getZoneCount(); i++) {
            house.getZone(i).printDevices();
        }
    }

    // ============================================================
    // СЕРИАЛИЗАЦИЯ: построчный файл «поле|поле|...».
    // Автосохранение при выходе, загрузка при старте.
    // ============================================================
    public boolean save(String path) {
        try (var out = new java.io.PrintWriter(path, "UTF-8")) {
            out.println("lastId|" + BaseDevice.getLastId());
            out.println("house|" + house.getName());

            int zoneIdx = 0;
            for (int i = 0; i < house.getZoneCount(); i++) {
                Zone zone = house.getZone(i);
                out.println("zone|" + zoneIdx + "|" + zone.getName() + "|"
                        + (zone.isActive() ? 1 : 0));
                for (BaseDevice device : zone.getDevices()) {
                    int status = device.getStatus().ordinal();
                    if (device instanceof Lamp lamp) {
                        out.println("lamp|" + lamp.getId() + "|" + lamp.getName() + "|"
                                + zoneIdx + "|" + status + "|" + (lamp.isOn() ? 1 : 0) + "|"
                                + lamp.getBrightness() + "|" + lamp.getSavedBrightness() + "|"
                                + lamp.getPolicyIndex());
                    } else if (device instanceof Thermostat thermo) {
                        out.println("thermo|" + thermo.getId() + "|" + thermo.getName() + "|"
                                + zoneIdx + "|" + status + "|" + thermo.getTarget());
                    } else if (device instanceof Sensor sensor) {
                        out.println("sensor|" + sensor.getId() + "|" + sensor.getName() + "|"
                                + zoneIdx + "|" + status + "|" + sensor.getType().ordinal() + "|"
                                + sensor.getHoldTimeSec() + "|" + sensor.getLastReading());
                    } else if (device instanceof DoorLock lock) {
                        out.println("lock|" + lock.getId() + "|" + lock.getName() + "|"
                                + zoneIdx + "|" + status + "|" + (lock.isLocked() ? 1 : 0));
                    }
                }
                zoneIdx++;
            }

            for (int i = 0; i < scenarios.size(); i++) {
                Scenario scenario = scenarios.get(i);
                out.println("scenario|" + scenario.getName() + "|" + scenario.getPriority() + "|"
                        + scenario.getState().ordinal() + "|" + scenario.getSensor().getId() + "|"
                        + scenario.getFromHour() + "|" + scenario.getToHour());
                for (ScenarioAction action : scenario.getActions()) {
                    out.println("action|" + i + "|" + action.kind().ordinal() + "|"
                            + action.target().getId());
                }
            }

            for (Journal.Event event : journal.getEvents()) {
                out.println("event|" + event.type().ordinal() + "|" + event.timestamp() + "|"
                        + event.description());
            }
            return true;
        } catch (Exception e) {
            return false;
        }
    }

    public boolean load(String path) {
        java.io.File file = new java.io.File(path);
        if (!file.exists()) {
            return false;
        }

        // Строим систему тихо: вывод при загрузке подавляется
        var oldOut = System.out;
        System.setOut(new java.io.PrintStream(java.io.OutputStream.nullOutputStream()));

        List<BaseDevice> loaded = new ArrayList<>();
        Map<Long, Integer> sensorIndexById = new HashMap<>();
        List<String> pendingNames = new ArrayList<>();
        List<Integer> pendingPriority = new ArrayList<>();
        List<int[]> pendingStateSensor = new ArrayList<>();  // state | sensorId
        List<int[]> pendingWindow = new ArrayList<>();       // from | to
        List<int[]> pendingActions = new ArrayList<>();      // сценарий | вид | устройство
        long lastId = 0;

        try {
            for (String line : java.nio.file.Files.readAllLines(file.toPath())) {
                String[] parts = line.split("\\|", -1);
                if (parts.length == 0 || parts[0].isEmpty()) {
                    continue;
                }
                String tag = parts[0];
                try {
                    switch (tag) {
                    case "lastId" -> lastId = Long.parseLong(parts[1]);
                    case "house" -> house.setName(parts[1]);
                    case "zone" -> {
                        house.addZone(parts[2]);
                        if (parts[3].equals("0")) {
                            house.getZone(Integer.parseInt(parts[1])).setActive(false);
                        }
                    }
                    case "lamp" -> {
                        BrightnessPolicy policy = parts[8].equals("0") ? new EcoBrightness()
                                : parts[8].equals("1") ? new StandardBrightness()
                                        : new EcoBrightness();
                        Lamp lamp = new Lamp(parts[2], policy);
                        lamp.restoreState(parts[5].equals("1"), Integer.parseInt(parts[6]),
                                Integer.parseInt(parts[7]));
                        lamp.restoreStatus(DeviceStatus.values()[Integer.parseInt(parts[4])]);
                        addDevice(lamp, Integer.parseInt(parts[3]));
                        lamp.restoreId(Long.parseLong(parts[1]));
                        loaded.add(lamp);
                    }
                    case "thermo" -> {
                        Thermostat thermo = new Thermostat(parts[2]);
                        thermo.restoreTarget(Integer.parseInt(parts[5]));
                        thermo.restoreStatus(DeviceStatus.values()[Integer.parseInt(parts[4])]);
                        addDevice(thermo, Integer.parseInt(parts[3]));
                        thermo.restoreId(Long.parseLong(parts[1]));
                        loaded.add(thermo);
                    }
                    case "sensor" -> {
                        Sensor sensor = new MotionSensor(parts[2], Integer.parseInt(parts[6]));
                        sensor.restoreStatus(DeviceStatus.values()[Integer.parseInt(parts[4])]);
                        sensor.restoreLastReading(parts[7]);
                        addDevice(sensor, Integer.parseInt(parts[3]));
                        sensor.restoreId(Long.parseLong(parts[1]));
                        loaded.add(sensor);
                        sensorIndexById.put(sensor.getId(), sensors.size());
                        sensors.add(sensor);
                    }
                    case "lock" -> {
                        DoorLock lock = new DoorLock(parts[2]);
                        lock.restoreStatus(DeviceStatus.values()[Integer.parseInt(parts[4])]);
                        lock.restoreLocked(parts[5].equals("1"));
                        addDevice(lock, Integer.parseInt(parts[3]));
                        lock.restoreId(Long.parseLong(parts[1]));
                        loaded.add(lock);
                    }
                    case "scenario" -> {
                        pendingNames.add(parts[1]);
                        pendingPriority.add(Integer.parseInt(parts[2]));
                        pendingStateSensor.add(new int[] { Integer.parseInt(parts[3]),
                                Integer.parseInt(parts[4]) });
                        pendingWindow.add(new int[] { Integer.parseInt(parts[5]),
                                Integer.parseInt(parts[6]) });
                    }
                    case "action" -> pendingActions.add(new int[] { Integer.parseInt(parts[1]),
                            Integer.parseInt(parts[2]), Integer.parseInt(parts[3]) });
                    case "event" -> journal.restoreEvent(new Journal.Event(
                            Journal.EventType.values()[Integer.parseInt(parts[1])], parts[2],
                            parts[3]));
                    default -> { }
                    }
                } catch (RuntimeException lineError) {
                    System.err.println("[Load] строка пропущена: " + lineError.getMessage());
                }
            }
        } catch (java.io.IOException e) {
            System.setOut(oldOut);
            System.out.println("[Load] ошибка чтения файла: " + e.getMessage());
            return false;
        } catch (RuntimeException e) {
            System.setOut(oldOut);
            System.out.println("[Load] файл повреждён: " + e.getMessage());
            return false;
        } finally {
            System.setOut(oldOut);
        }

        // Сценарии создаются после устройств: датчик ищется по id
        for (int i = 0; i < pendingNames.size(); i++) {
            long sensorId = pendingStateSensor.get(i)[1];
            int sensorIdx = sensorIndexById.getOrDefault(sensorId, 0);
            Scenario scenario = addScenario(pendingNames.get(i), pendingPriority.get(i),
                    sensorIdx, pendingWindow.get(i)[0], pendingWindow.get(i)[1]);
            // «Сработал» — отметка факта: после загрузки сценарий продолжает работать
            ScenarioState restored = ScenarioState.values()[pendingStateSensor.get(i)[0]];
            scenario.setState(restored == ScenarioState.FIRED ? ScenarioState.ACTIVE : restored);
        }
        for (int[] action : pendingActions) {
            addScenarioAction(action[0], ScenarioAction.Kind.values()[action[1]], action[2]);
        }

        BaseDevice.setLastId(lastId); // нумерация продолжается
        System.out.println("[Load] состояние загружено: \"" + house.getName() + "\", зон: "
                + house.getZoneCount() + ", устройств: " + loaded.size() + ", сценариев: "
                + scenarios.size() + ", событий: " + journal.size());
        return true;
    }
}