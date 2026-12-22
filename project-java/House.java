import java.util.ArrayList;
import java.util.List;
import java.util.Optional;

// Дом: КОМПОЗИЦИЯ (ЛР 2) — владеет зонами по значению,
// зоны умирают вместе с домом (сборщик мусора убирает недостижимые).
public class House {

    private String name;
    private final List<Zone> zones;

    public House(String name) {
        this.name = name;
        this.zones = new ArrayList<>();
        System.out.println("[Дом] Создан: \"" + name + "\"");
    }

    public String getName() {
        return name;
    }

    public int getZoneCount() {
        return zones.size();
    }

    // Композиция: дом САМ создаёт зону (целое создаёт часть)
    public void addZone(String zoneName) {
        zones.add(new Zone(zoneName));
        System.out.println("[Дом] Добавлена зона \"" + zoneName + "\". Всего зон: " + zones.size());
    }

    // Для загрузки состояния из файла
    public void setName(String newName) {
        name = newName;
    }

    // Зоны с номерами: меню показывает список перед выбором номера
    public void printZones() {
        System.out.println("  зоны дома:");
        for (int i = 0; i < zones.size(); i++) {
            System.out.println("  " + i + " — " + zones.get(i).getName());
        }
    }

    public Optional<Zone> findZone(String zoneName) {
        for (Zone zone : zones) {
            if (zone.getName().equals(zoneName)) {
                return Optional.of(zone);
            }
        }
        return Optional.empty();
    }

    // Доступ к зоне по индексу (для контроллера; бросит исключение при неверном индексе)
    public Zone getZone(int index) {
        return zones.get(index);
    }

    // В какой зоне стоит устройство (null — устройства нет ни в одной зоне)
    public Zone findDeviceZone(long deviceId) {
        for (Zone zone : zones) {
            if (zone.findDevice(deviceId).isPresent()) {
                return zone; // устройство стоит в этой зоне
            }
        }
        return null;
    }

    public int countAllDevices() {
        int total = 0;
        for (Zone zone : zones) {
            total += zone.getDeviceCount();
        }
        return total;
    }

    public void printInfo() {
        System.out.println("=== Дом \"" + name + "\" ===");
        System.out.println("Зон: " + zones.size() + ", всего устройств: " + countAllDevices());
        for (Zone zone : zones) {
            zone.printContents();
        }
        System.out.println("========================");
    }
}
