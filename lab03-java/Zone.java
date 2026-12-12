import java.util.ArrayList;
import java.util.List;
import java.util.Optional;

/**
 * Зона дома.
 *
 * Агрегация: зона хранит ссылки на лампы, созданные СНАРУЖИ,
 * и не управляет их временем жизни (в Java им управляет сборщик мусора).
 * В ЛР 2 (C++) то же самое делали невладеющие указатели Lamp*.
 */
public class Zone {

    private static final int MAX_DEVICES = 4;

    private final String name;
    private boolean active;
    private final List<Lamp> lamps; // агрегация: ссылки на внешние объекты

    public Zone(String name) {
        this.name = name;
        this.active = true;
        this.lamps = new ArrayList<>();
        System.out.println("[Зона] Создана: \"" + name + "\"");
    }

    public String getName() {
        return name;
    }

    public boolean isActive() {
        return active;
    }

    public int getDeviceCount() {
        return lamps.size();
    }

    public void setActive(boolean active) {
        this.active = active;
        System.out.println("[Зона] \"" + name + "\" теперь " + (active ? "АКТИВНА" : "ОТКЛЮЧЕНА"));
    }

    public boolean addLamp(Lamp lamp) {
        if (lamp == null) {
            System.out.println("[Зона] Нельзя добавить пустую лампу в \"" + name + "\".");
            return false;
        }

        // Проверка правила: ёмкость зоны
        if (lamps.size() >= MAX_DEVICES) {
            System.out.println("[Зона] ОШИБКА: зона \"" + name + "\" заполнена (максимум "
                    + MAX_DEVICES + " устройств). Нельзя добавить \"" + lamp.getName() + "\".");
            return false;
        }

        // Проверка правила: дубликаты в одной зоне
        for (Lamp existing : lamps) {
            if (existing.getId() == lamp.getId()) {
                System.out.println("[Зона] Лампа \"" + lamp.getName()
                        + "\" уже находится в зоне \"" + name + "\".");
                return false;
            }
        }

        lamps.add(lamp);
        System.out.println("[Зона] Добавлена \"" + lamp.getName() + "\" в \"" + name
                + "\". Устройств: " + lamps.size());
        return true;
    }

    public boolean removeLampById(long id) {
        for (int i = 0; i < lamps.size(); i++) {
            if (lamps.get(i).getId() == id) {
                System.out.println("[Зона] Удалена \"" + lamps.get(i).getName() + "\" из \"" + name + "\".");
                lamps.remove(i);
                return true;
            }
        }
        System.out.println("[Зона] Лампа id=" + id + " не найдена в \"" + name + "\".");
        return false;
    }

    public Optional<Lamp> findLampById(long id) {
        for (Lamp lamp : lamps) {
            if (lamp.getId() == id) {
                return Optional.of(lamp);
            }
        }
        return Optional.empty();
    }

    public boolean executeTurnOnAll() {
        // Проверка правила: автоматика работает только в активной зоне
        if (!active) {
            System.out.println("[Зона] ОШИБКА: зона \"" + name
                    + "\" ОТКЛЮЧЕНА. Команды автоматики игнорируются.");
            return false;
        }

        System.out.println("[Зона] Выполняется команда «включить всё» в \"" + name + "\"...");
        for (Lamp lamp : lamps) {
            lamp.turnOn();
        }
        return true;
    }

    @Override
    public String toString() {
        StringBuilder sb = new StringBuilder();
        sb.append("Зона \"").append(name)
                .append("\" [").append(active ? "АКТИВНА" : "ОТКЛЮЧЕНА")
                .append(", устройств: ").append(lamps.size()).append("]:\n");

        if (lamps.isEmpty()) {
            sb.append("  (устройств нет)\n");
        } else {
            for (Lamp lamp : lamps) {
                sb.append(lamp).append('\n');
            }
        }
        return sb.toString();
    }
}
