import java.util.ArrayList;
import java.util.List;
import java.util.Optional;

/**
 * Дом.
 *
 * Композиция: дом САМ создаёт зоны внутри метода addZone и не принимает их
 * снаружи готовыми. В ЛР 2 (C++) зоны хранились по значению (vector&lt;Zone&gt;) и
 * гарантированно умирали вместе с домом; в Java «умирает вместе» — лишь
 * следствие того, что на части больше нет ссылок, а решает это сборщик мусора.
 */
public class House {

    private final String name;
    private final List<Zone> zones; // композиция: дом создаёт зоны сам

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

    /**
     * Композиция: часть (зона) создаётся самим целым, наружу при создании
     * не отдаётся.
     */
    public void addZone(String zoneName) {
        zones.add(new Zone(zoneName));
        System.out.println("[Дом] Добавлена зона \"" + zoneName + "\". Всего зон: " + zones.size());
    }

    public Optional<Zone> findZone(String zoneName) {
        for (Zone zone : zones) {
            if (zone.getName().equals(zoneName)) {
                return Optional.of(zone);
            }
        }
        return Optional.empty();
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
            System.out.print(zone);
        }
        System.out.println("========================");
    }

    @Override
    public String toString() {
        return "Дом \"" + name + "\", зон: " + zones.size();
    }

    /**
     * Демонстрация сборщика мусора: деструктора в Java нет, поэтому сообщение
     * об уничтожении появится не при выходе из блока, а когда сборщик мусора
     * соберёт недостижимый объект.
     *
     * ВНИМАНИЕ: finalize() устарел начиная с Java 18 и используется здесь
     * ТОЛЬКО для наглядной демонстрации работы GC (учебная ЛР).
     */
    @Override
    @SuppressWarnings({"deprecation", "removal"})
    protected void finalize() throws Throwable {
        System.out.println("[Дом] Уничтожен СБОРОМ МУСОРА: \"" + name
                + "\" (содержал " + zones.size() + " зон)");
    }
}
