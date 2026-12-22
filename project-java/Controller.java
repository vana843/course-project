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

    public void addScenarioAction(int scenarioIndex, ScenarioAction.Kind kind,
                                  long targetDeviceId) {
        BaseDevice device = findDevice(targetDeviceId);
        if (device == null) {
            System.out.println("  устройство #" + targetDeviceId + " не найдено");
            return;
        }
        scenarios.get(scenarioIndex).addAction(new ScenarioAction(kind, device));
    }

    public int getScenarioCount() {
        return scenarios.size();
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
        // 1. Кандидаты: активные сценарии, чьё условие выполнено
        List<Scenario> firing = new ArrayList<>(scenarios.stream()
                .filter(s -> s.getState() == ScenarioState.ACTIVE)     // черновик/отключён не срабатывает
                .filter(s -> s.inWindow(hour))                         // окно расписания
                .filter(s -> lastReadings.containsKey(s.getSensor().getId())) // показание было
                .toList());
        if (firing.isEmpty()) {
            System.out.println("[Controller] условий нет (час " + hour + ":00)");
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
}
