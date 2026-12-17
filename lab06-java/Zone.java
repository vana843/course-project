import java.util.ArrayList;
import java.util.List;
import java.util.Optional;

// Зона: агрегация (ЛР 3), устройства — наследники BaseDevice (ЛР 4).
// ЛР 5: правила (ёмкость, дубликаты, активность) теперь БРОСАЮТ исключения.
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

    public void setActive(boolean active) {
        this.active = active;
        System.out.println("[Зона] \"" + name + "\" теперь " + (active ? "АКТИВНА" : "ОТКЛЮЧЕНА"));
    }

    // ЛР 5: нарушения правил -> исключения вместо сообщений
    public void addDevice(BaseDevice device) {
        if (device == null) {
            return;
        }
        if (devices.size() >= MAX_DEVICES) {
            throw new ZoneCapacityException("зона \"" + name + "\" заполнена (максимум "
                    + MAX_DEVICES + " устройств): \"" + device.getName() + "\" не помещается");
        }
        for (BaseDevice existing : devices) {
            if (existing.getId() == device.getId()) {
                throw new DuplicateDeviceException("устройство \"" + device.getName()
                        + "\" уже в зоне \"" + name + "\"");
            }
        }
        devices.add(device);
        System.out.println("[Зона] Добавлена \"" + device.getName() + "\" в \"" + name
                + "\". Устройств: " + devices.size());
    }

    public boolean removeDeviceById(long id) {
        for (int i = 0; i < devices.size(); i++) {
            if (devices.get(i).getId() == id) {
                System.out.println("[Зона] Удалена \"" + devices.get(i).getName() + "\" из \"" + name + "\".");
                devices.remove(i);
                return true;
            }
        }
        return false;
    }

    // ЛР 6: ПЕРЕГРУЗКА — одно имя findDevice, две версии:
    // поиск по инвентарному номеру и поиск по названию.
    // Разрешение происходит ПРИ КОМПИЛЯЦИИ, по типу аргумента.
    public Optional<BaseDevice> findDevice(long id) {
        for (BaseDevice device : devices) {
            if (device.getId() == id) {
                return Optional.of(device);
            }
        }
        return Optional.empty();
    }

    // ЛР 6: перегрузка по названию — то же имя findDevice, другая версия
    public Optional<BaseDevice> findDevice(String name) {
        for (BaseDevice device : devices) {
            if (device.getName().equals(name)) {
                return Optional.of(device);
            }
        }
        return Optional.empty();
    }

    // ЛР 5: неактивная зона -> исключение; команды — только Switchable
    // (датчики не переключаются: instanceof = проверка типа во время выполнения)
    public void executeTurnOnAll() {
        if (!active) {
            throw new ZoneInactiveException("зона \"" + name
                    + "\" отключена — команды автоматики игнорируются");
        }
        System.out.println("[Зона] Выполняется команда «включить всё» в \"" + name + "\"...");
        for (BaseDevice device : devices) {
            if (device instanceof Switchable switchable) {
                switchable.turnOn();
            } else {
                System.out.println("[Зона] \"" + device.getName()
                        + "\" — не переключаемое устройство, команда отклонена");
            }
        }
    }

    public void printContents() {
        System.out.println("Зона \"" + name + "\" [" + (active ? "АКТИВНА" : "ОТКЛЮЧЕНА")
                + ", устройств: " + devices.size() + "]:");
        if (devices.isEmpty()) {
            System.out.println("  (устройств нет)");
            return;
        }
        for (BaseDevice device : devices) {
            System.out.println("    " + device.stateLine());
        }
    }
}
