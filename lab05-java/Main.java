import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

// Демонстрационная программа ЛР 5 (часть 2): полиморфизм на Java
public class Main {

    public static void main(String[] args) {
        System.out.println("========== ЛР 5, ЧАСТЬ 2: ПОЛИМОРФИЗМ (Java) ==========\n");

        System.out.println("--- Создание устройств ---\n");
        Lamp livingLamp = new Lamp("Свет в гостиной", new StandardBrightness());
        MotionSensor hallSensor = new MotionSensor("Датчик движения в прихожей");
        Thermostat thermostat = new Thermostat("Термостат в спальне");

        // П. 4: раннее и позднее связывание
        System.out.println("\n--- Раннее и позднее связывание ---");
        BaseDevice ref = livingLamp;
        System.out.println("ref.kind()     -> " + ref.kind()
                + "   (РАННЕЕ: final-метод, вызов разрешён при компиляции — версия базы)");
        System.out.println("ref.describe() -> " + ref.describe()
                + "\n   (ПОЗДНЕЕ: виртуальный метод — версия по настоящему типу объекта)");
        System.out.println("livingLamp.kind() -> " + livingLamp.kind() + " (через ссылку Lamp)");

        // П. 6: конфигурирование
        System.out.println("\n--- Конфигурирование: статическое и динамическое ---");
        livingLamp.turnOn(); // политика задана при создании: Стандартный, 60%
        System.out.println("Подменяем объект поведения: Standard -> Eco (во время работы)");
        livingLamp.setPolicy(new EcoBrightness());
        livingLamp.turnOff();
        livingLamp.turnOn(); // теперь 30% — поведение изменилось

        // П. 5: instanceof — включить можно только Switchable
        System.out.println("\n--- instanceof: кто реализует Switchable? ---");
        List<BaseDevice> devices = new ArrayList<>();
        devices.add(livingLamp);
        devices.add(hallSensor);
        devices.add(thermostat);
        for (BaseDevice device : devices) {
            if (device instanceof Switchable switchable) {
                switchable.turnOn();
                System.out.println("  -> " + device.getName() + ": объект реализует Switchable\n");
            } else {
                System.out.println("  -> " + device.getName()
                        + ": не Switchable — на управление не реагирует\n");
            }
        }

        // Стандартный интерфейс языка: Comparable (сортировка по имени)
        System.out.println("\n--- Comparable: сортировка ламп по имени ---\n");
        List<Lamp> lamps = new ArrayList<>();
        lamps.add(new Lamp("Свет в коридоре", new StandardBrightness()));
        lamps.add(new Lamp("Ночник на кухне", new StandardBrightness()));
        lamps.add(new Lamp("Аварийный свет", new StandardBrightness()));
        System.out.println("До сортировки:");
        for (Lamp lamp : lamps) {
            System.out.println("  " + lamp.stateLine());
        }
        Collections.sort(lamps); // сортировка знает только о Comparable
        System.out.println("После Collections.sort:");
        for (Lamp lamp : lamps) {
            System.out.println("  " + lamp.stateLine());
        }

        // П. 7: исключения + блок finally
        System.out.println("\n--- Исключения: правила стали исключениями ---\n");
        House house = new House("Коттедж на холме");
        house.addZone("Гостиная");
        house.addZone("Спальня");
        Zone living = house.findZone("Гостиная").orElseThrow();
        Zone bedroom = house.findZone("Спальня").orElseThrow();

        living.addDevice(livingLamp);
        living.addDevice(new Lamp("Ночник на кухне", new StandardBrightness()));
        living.addDevice(new Lamp("Свет в коридоре", new StandardBrightness()));
        living.addDevice(new Lamp("Аварийный свет", new StandardBrightness()));

        // ёмкость зоны: 5-е устройство -> ZoneCapacityException (не проверяемое)
        try {
            living.addDevice(new Lamp("Настольная лампа", new StandardBrightness()));
        } catch (ZoneCapacityException e) {
            System.out.println("  [перехвачено ZoneCapacityException] " + e.getMessage());
        } finally {
            System.out.println("  [finally] попытка добавления устройства зафиксирована в журнале");
        }

        // проверяемое исключение: обязателен catch или throws
        try {
            livingLamp.setBrightness(150);
        } catch (BrightnessRangeException e) {
            System.out.println("  [перехвачено BrightnessRangeException] " + e.getMessage());
        } catch (DeviceOffException e) {
            System.out.println("  [перехвачено DeviceOffException] " + e.getMessage());
        } finally {
            System.out.println("  [finally] попытка смены яркости зафиксирована");
        }

        // дубликат устройства: спальня пока пуста — сначала добавление, затем дубль
        try {
            bedroom.addDevice(livingLamp); // добавили
            bedroom.addDevice(livingLamp); // тот же объект ещё раз -> исключение
        } catch (DuplicateDeviceException e) {
            System.out.println("  [перехвачено DuplicateDeviceException] " + e.getMessage());
        } finally {
            System.out.println("  [finally] попытка добавления дубликата зафиксирована");
        }

        // неактивная зона: автоматика -> исключение
        living.setActive(false);
        try {
            living.executeTurnOnAll();
        } catch (ZoneInactiveException e) {
            System.out.println("  [перехвачено ZoneInactiveException] " + e.getMessage());
        } finally {
            System.out.println("  [finally] попытка автоматики зафиксирована");
        }

        System.out.println("\n========== КОНЕЦ ==========");
        System.out.println("(В Java нет деструкторов и раннего связывания обычных методов —");
        System.out.println(" раннее связывание дают final/static/private-методы и перегрузка.)");
    }
}
