import java.util.ArrayList;
import java.util.List;

// Демонстрационная программа ЛР 6 (часть 2): статический полиморфизм на Java
public class Main {

    public static void main(String[] args) {
        System.out.println("========== ЛР 6, ЧАСТЬ 2: СТАТИЧЕСКИЙ ПОЛИМОРФИЗМ (Java) ==========\n");

        // ============================================================
        // П. 1: ПЕРЕГРУЗКА МЕТОДОВ — поиск по названию и по инвентарному номеру
        // ============================================================
        System.out.println("--- Создание устройств и перегрузка findDevice ---\n");
        Lamp livingLamp = new Lamp("Свет в гостиной", new StandardBrightness());
        MotionSensor hallSensor = new MotionSensor("Датчик движения в прихожей");
        Thermostat thermostat = new Thermostat("Термостат в спальне");

        House house = new House("Коттедж на холме");
        house.addZone("Гостиная");
        Zone living = house.findZone("Гостиная").orElseThrow();

        living.addDevice(livingLamp);
        living.addDevice(hallSensor);
        living.addDevice(thermostat);

        // Обе версии findDevice: компилятор выбирает по типу аргумента
        System.out.println("Поиск по номеру 1: "
                + living.findDevice(1).map(BaseDevice::getName).orElse("не найдено"));
        System.out.println("Поиск по имени: "
                + living.findDevice("Термостат в спальне").map(BaseDevice::getName).orElse("не найдено"));

        // ============================================================
        // П. 2 + 3: КЛАСС MONEY — plus/times/сравнения вместо операторов
        // ============================================================
        System.out.println("\n--- Money: методы вместо перегрузки операторов ---");
        Money pricePerLamp = new Money(2, 50);  // 2 руб. 50 коп. — цена лампы
        Money installation = new Money(5, 0);   // 5 руб. — монтаж

        // В Java НЕТ перегрузки операторов: вместо price * 3 + installation + 0,99
        // пишем цепочку методов. Имя метода читается как действие.
        Money bill = pricePerLamp.times(3).plus(installation).plusAssign(new Money(0, 99));
        System.out.println("Смета (цена * 3 + монтаж + 0,99): " + bill);
        System.out.println("цена < монтажа:  " + (pricePerLamp.compareTo(installation) < 0));
        System.out.println("цена == 2,50:    " + pricePerLamp.equals(new Money(2, 50)));

        // Аналог friend: класс из того же пакета печатает закрытые копейки
        System.out.println("MoneyPrinter (аналог friend operator<<):");
        MoneyPrinter.print(bill);

        // ============================================================
        // П. 3: печать иерархии — позднее связывание внутри toString
        // ============================================================
        System.out.println("\n--- println для иерархии: настоящее описание через базу ---");
        List<BaseDevice> devices = new ArrayList<>();
        devices.add(livingLamp);
        devices.add(hallSensor);
        devices.add(thermostat);
        for (BaseDevice device : devices) {
            System.out.println(device); // печатает лампу как лампу, датчик как датчик
        }

        // ============================================================
        // П. 4: ОБОБЩЁННЫЙ МЕТОД С ГРАНИЦЕЙ <T extends Number>
        // ============================================================
        System.out.println("\n--- Обобщённый метод percent ---");
        System.out.println("percent(2, 4)    = " + Statistics.percent(2, 4)
                + " % устройств включено (T = Integer)");
        System.out.println("percent(1.5, 6.0) = " + Statistics.percent(1.5, 6.0)
                + " % счёта оплачено (T = Double)");
        // Statistics.percent("3", "12"); // не скомпилируется:
        // incompatible types: String cannot be converted to T where T extends Number

        // ============================================================
        // П. 5: ОБОБЩЁННЫЙ КЛАСС CATALOG (используется с двумя типами)
        // ============================================================
        System.out.println("\n--- Обобщённый класс Catalog ---");
        Catalog<Lamp> lampCatalog = new Catalog<>("Каталог ламп");
        lampCatalog.add(new Lamp("Ночник", new EcoBrightness()));
        lampCatalog.add(new Lamp("Торшер", new StandardBrightness()));
        System.out.println(lampCatalog.getName() + ": " + lampCatalog.size()
                + " ламп, из них переключаемых: " + lampCatalog.countSwitchable());
        System.out.println("lampCatalog.get(0).describe() -> " + lampCatalog.get(0).describe()
                + "  (тип известен точно, без instanceof)");

        Catalog<BaseDevice> allDevices = new Catalog<>("Все устройства дома");
        allDevices.add(new MotionSensor("Датчик в кладовке"));
        allDevices.takeAll(lampCatalog); // U = Lamp: лампы — тоже BaseDevice
        System.out.println("После takeAll: в общем каталоге " + allDevices.size() + " устройств, "
                + "в каталоге ламп осталось " + lampCatalog.size());
        System.out.println("Из них переключаемых (Switchable): " + allDevices.countSwitchable());

        // Catalog<MotionSensor> тоже компилируется: наследник BaseDevice
        Catalog<MotionSensor> sensorCatalog = new Catalog<>("Каталог датчиков");
        sensorCatalog.add(new MotionSensor("Датчик в кладовке"));
        System.out.println("sensorCatalog: " + sensorCatalog.size() + " датчик(ов), "
                + "переключаемых: " + sensorCatalog.countSwitchable() + " (датчики — не Switchable)");

        // Каталог, где U НЕ наследник T, не скомпилируется:
        // lampCatalog.takeAll(allDevices); // U = BaseDevice не наследник Lamp
        // Catalog<String> broken;          // String не наследник BaseDevice

        // ============================================================
        // ЛР 5: исключения сохранены (краткое напоминание)
        // ============================================================
        System.out.println("\n--- Исключения (правила из ЛР 5) ---");

        // Лампа ВЫКЛЮЧЕНА -> DeviceOffException (проверяемое)
        try {
            livingLamp.setBrightness(150);
        } catch (DeviceOffException e) {
            System.out.println("  [перехвачено DeviceOffException] " + e.getMessage());
        }

        // Включаем лампу -> теперь BrightnessRangeException (150 вне диапазона)
        livingLamp.turnOn();
        try {
            livingLamp.setBrightness(150);
        } catch (BrightnessRangeException e) {
            System.out.println("  [перехвачено BrightnessRangeException] " + e.getMessage());
        } catch (DeviceOffException e) {
            System.out.println("  [перехвачено DeviceOffException] " + e.getMessage());
        }

        System.out.println("\n========== КОНЕЦ ==========");
        System.out.println("(В Java нет перегрузки операторов и friend —");
        System.out.println(" арифметику выражают методами (plus, times),");
        System.out.println(" а близость доступа — модификатором уровня пакета.)");
    }
}
