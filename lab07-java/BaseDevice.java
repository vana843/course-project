import java.util.ArrayList;

// Абстрактный базовый класс иерархии (из ЛР 4).
// ЛР 5: добавлен final-метод kind() — демонстрация РАННЕГО связывания.
public abstract class BaseDevice {

    private static long lastId = 0;
    private static long createdCount = 0;

    protected final long id;
    protected String name;
    private DeviceLog log;

    protected BaseDevice(String name) {
        this.id = nextId();
        this.name = name;
        this.log = new DeviceLog();
        createdCount++;
        System.out.println("[BaseDevice] создан #" + id + " \"" + name + "\"");
    }

    public static long nextId() {
        return ++lastId;
    }

    public static long totalCreated() {
        return createdCount;
    }

    public String getName() {
        return name;
    }

    public long getId() {
        return id;
    }

    public void addLogLine(String entry) {
        log.add(name + ": " + entry);
    }

    public void printLog() {
        System.out.println("Журнал устройства \"" + name + "\":");
        log.printAll();
    }

    // РАННЕЕ связывание: final-метод НЕ МОЖЕТ быть переопределён, поэтому
    // вызов разрешается при компиляции — всегда версия BaseDevice,
    // даже если в объекте лежит наследник.
    public final String kind() {
        return "устройство";
    }

    // ПОЗДНЕЕ связывание: метод виртуальный — версия выбирается
    // по настоящему типу объекта во время работы.
    public String describe() {
        return "Устройство #" + id + " \"" + name + "\"";
    }

    // ЛР 6, аналог оператора вывода для всей иерархии: toString вызывается
    // стандартным println(device) и внутри делегирует ВИРТУАЛЬНОМУ describe(),
    // поэтому печатается описание НАСТОЯЩЕГО типа объекта.
    // Дружественность не нужна: describe() открытый.
    @Override
    public String toString() {
        return describe();
    }

    public abstract String stateLine();

    public void printReport() {
        System.out.println(describe());
        System.out.println("    " + stateLine());
    }
}
