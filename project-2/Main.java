// Демонстрационная программа ЛР 4 (часть 2): иерархия «Умный дом» на Java
public class Main {

    public static void main(String[] args) {
        System.out.println("========== ЛР 4, ЧАСТЬ 2: НАСЛЕДОВАНИЕ (Java) ==========\n");

        demoStrings();

        System.out.println("\n--- Создание устройств (порядок конструкторов) ---\n");
        Lamp livingLamp = new Lamp("Свет в гостиной", 70);
        MotionSensor hallSensor = new MotionSensor("Датчик движения в прихожей");

        System.out.println("\nСтатика: BaseDevice.nextId() -> " + BaseDevice.nextId()
                + ", всего создано: " + BaseDevice.totalCreated());

        System.out.println("\n--- Полиморфизм: список BaseDevice ---\n");
        java.util.List<BaseDevice> devices = new java.util.ArrayList<>();
        devices.add(livingLamp);
        devices.add(hallSensor);
        devices.add(new Lamp()); // конструктор по умолчанию через this(...)

        for (BaseDevice device : devices) {
            device.printReport(); // унаследованный вызов: describe() + stateLine()
        }

        System.out.println("\n--- Правила лампы ---\n");
        livingLamp.turnOn();
        livingLamp.setBrightness(85);  // OK
        livingLamp.setBrightness(150); // вне диапазона -> отказ
        livingLamp.turnOff();
        livingLamp.setBrightness(20);  // выключена -> отказ

        System.out.println("\n--- this: передача текущего объекта ---\n");
        livingLamp.pairWith(hallSensor); // внутри: sensor.acceptLamp(this)

        System.out.println("\n--- Поверхностная копия (конструктор копирования) ---\n");
        livingLamp.addLogLine("включена вручную");
        Lamp lampCopy = new Lamp(livingLamp); // журнал общий с оригиналом
        lampCopy.addLogLine("запись через КОПИЮ");
        System.out.println("Журнал оригинала (запись копии видна и здесь):");
        livingLamp.printLog();

        System.out.println("\n--- Глубокая копия (deepCopy) ---\n");
        BaseDevice lampClone = livingLamp.deepCopy();
        lampClone.addLogLine("запись через КЛОН");
        System.out.println("Журнал оригинала (запись клона НЕ видна):");
        livingLamp.printLog();
        System.out.println("Журнал клона:");
        lampClone.printLog();

        System.out.println("\n--- Сравнение по содержимому (equals/hashCode) ---\n");
        Lamp lampTwin = new Lamp(livingLamp); // копия: то же имя, новый инвентарный номер
        System.out.println("lampTwin.equals(livingLamp): " + lampTwin.equals(livingLamp)
                + " (совпадает имя устройства)");
        System.out.println("lampTwin == livingLamp: " + (lampTwin == livingLamp)
                + " (разные объекты — == сравнивает ссылки)");
        System.out.println("hashCode совпадают: " + (lampTwin.hashCode() == livingLamp.hashCode()));
        Lamp otherLamp = new Lamp("Ночник на кухне", 10);
        System.out.println("otherLamp.equals(livingLamp): " + otherLamp.equals(livingLamp)
                + " (имена разные)");

        System.out.println("\n========== КОНЕЦ ДЕМОНСТРАЦИИ ==========");
        System.out.println("(Деструкторов в Java нет — объекты уничтожает сборщик мусора, поэтому");
        System.out.println(" порядок вызова деструкторов и виртуальный деструктор — только в C++.)");
    }

    // Строки: конкатенация, поиск (indexOf), подстрока (substring), сравнение
    private static void demoStrings() {
        System.out.println("--- Строки (String) ---\n");

        String name = "Свет в гостиной";
        String detail = "(основной канал)";

        String label = "Лампа: " + name;
        String full = label + " " + detail;
        System.out.println("Конкатенация: " + full);

        int pos = name.indexOf("гостиной");
        if (pos >= 0) {
            String room = name.substring(pos);
            System.out.println("Найдено с позиции " + pos + ", подстрока: \"" + room + "\"");
        }

        if (name.equals("Свет в гостиной")) {
            System.out.println("Сравнение equals: имя совпало с \"Свет в гостиной\"");
        }
    }
}
