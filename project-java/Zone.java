import java.util.ArrayList;
import java.util.List;
import java.util.Optional;

// Зона: агрегация (ЛР 3), устройства — наследники BaseDevice (ЛР 4).
// ЛР 5: правила (ёмкость, дубликаты, активность) БРОСАЮТ исключения.
// ЛР 7: ручные циклы заменены потоками (Stream API).
public class Zone {

    public static final int MAX_DEVICES = 4;

    private final String name;
    private boolean active;
    private final List<BaseDevice> devices;

    public Zone(String name) {
        this.name = name;
        this.active = true;
        this.devices = new ArrayList<>();
        System.out.println("[Зона] Создана: \"" + name + "\"");
    }

    public String getName() {
        return name;
    }

    public boolean isActive() {
        return active;
    }

    public int getDeviceCount() {
        return devices.size();
    }

    public List<BaseDevice> getDevices() {
        return List.copyOf(devices); // копия: наружу состояние не отдаём
    }

    public void setActive(boolean active) {
        this.active = active;
        System.out.println("[Зона] \"" + name + "\" теперь " + (active ? "АКТИВНА" : "ОТКЛЮЧЕНА"));
    }

    // ЛР 5: нарушения правил -> исключения
    public void addDevice(BaseDevice device) {
        if (device == null) {
            return;
        }
        if (devices.size() >= MAX_DEVICES) {
            throw new ZoneCapacityException("зона \"" + name + "\" заполнена (максимум "
                    + MAX_DEVICES + " устройств): \"" + device.getName() + "\" не помещается");
        }
        // ЛР 7: anyMatch вместо ручного цикла — есть ли уже такое устройство
        if (devices.stream().anyMatch(existing -> existing.getId() == device.getId())) {
            throw new DuplicateDeviceException("устройство \"" + device.getName()
                    + "\" уже в зоне \"" + name + "\"");
        }
        devices.add(device);
        System.out.println("[Зона] Добавлена \"" + device.getName() + "\" в \"" + name
                + "\". Устройств: " + devices.size());
    }

    public boolean removeDeviceById(long id) {
        // ЛР 7: removeIf вместо ручного цикла
        boolean removed = devices.removeIf(device -> device.getId() == id);
        if (removed) {
            System.out.println("[Зона] Удалено устройство #" + id + " из \"" + name + "\".");
        }
        return removed;
    }

    // ЛР 6: ПЕРЕГРУЗКА — одно имя findDevice, две версии.
    // ЛР 7: ручной цикл стал потоком: filter(...).findFirst() (аналог find_if)
    public Optional<BaseDevice> findDevice(long id) {
        return devices.stream()
                .filter(device -> device.getId() == id)
                .findFirst();
    }

    // ЛР 6: перегрузка по названию — то же имя, другая версия; тоже поток
    public Optional<BaseDevice> findDevice(String name) {
        return devices.stream()
                .filter(device -> device.getName().equals(name))
                .findFirst();
    }

    // ЛР 5: неактивная зона -> исключение; команды — только Switchable.
    // ЛР 7: ручной цикл заменён forEach
    public void executeTurnOnAll() {
        if (!active) {
            throw new ZoneInactiveException("зона \"" + name
                    + "\" отключена — команды автоматики игнорируются");
        }
        System.out.println("[Зона] Выполняется команда «включить всё» в \"" + name + "\"...");
        devices.forEach(device -> {
            if (device instanceof Switchable switchable) {
                switchable.turnOn();
            } else {
                System.out.println("[Зона] \"" + device.getName()
                        + "\" — датчик, команды управления не принимает");
            }
        });
    }

    public void printContents() {
        System.out.println("Зона \"" + name + "\" [" + (active ? "АКТИВНА" : "ОТКЛЮЧЕНА")
                + ", устройств: " + devices.size() + "]:");
        if (devices.isEmpty()) {
            System.out.println("  (устройств нет)");
            return;
        }
        devices.forEach(device -> System.out.println("    " + device.stateLine()));
    }

    // Список устройств зоны с инвентарными номерами: меню показывает его
    // перед каждым вопросом «id устройства», чтобы не помнить номера
    public void printDevices() {
        System.out.println("  Зона \"" + name + "\":");
        if (devices.isEmpty()) {
            System.out.println("    (устройств нет)");
            return;
        }
        for (BaseDevice device : devices) {
            System.out.println("    id " + device.getId() + " — \"" + device.getName()
                    + "\" [" + device.getStatus().ru() + "]");
        }
    }
}
