// Абстрактный базовый класс иерархии устройств умного дома (маска Base*).
// Создать BaseDevice нельзя — только наследников (абстрактный метод stateLine).
public abstract class BaseDevice {

    // Статические члены: одно значение на все устройства (п. 11 задания)
    private static long lastId = 0;
    private static long createdCount = 0;

    // protected: наследники работают с этими полями напрямую в своих
    // describe()/stateLine(), остальному коду доступ закрыт.
    // Ни private (наследникам нужен прямой доступ), ни public (состояние
    // устройства — результат последней успешной команды, менять его в обход
    // правил нельзя).
    protected final long id;
    protected String name;
    private DeviceLog log;

    // protected-конструктор: создавать BaseDevice может только наследник
    protected BaseDevice(String name) {
        this.id = nextId(); // this различает поле и локальную переменную
        this.name = name;
        this.log = new DeviceLog();
        createdCount++;
        System.out.println("[BaseDevice] создан #" + id + " \"" + name + "\"");
    }

    // Поверхностная копия: журнал общий с оригиналом (ссылка скопирована)
    protected BaseDevice(BaseDevice other) {
        this.id = nextId();
        this.name = other.name;
        this.log = other.log;
        createdCount++;
        System.out.println("[BaseDevice] копия #" + id + " \"" + name
                + "\" (журнал ОБЩИЙ с оригиналом — поверхностная копия)");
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

    // Глубокая копия журнала: у копии появляется собственный экземпляр
    protected void makeLogOwn() {
        this.log = new DeviceLog(this.log);
        System.out.println("[BaseDevice] у копии теперь СВОЙ журнал (глубокая копия содержимого)");
    }

    // Есть реализация — наследник может дополнить её (super.describe()) или заменить
    public String describe() {
        return "Устройство #" + id + " \"" + name + "\"";
    }

    // Абстрактный метод: у каждого наследника своя строка состояния
    public abstract String stateLine();

    // Глубокая копия через базовый класс (аналог Clone() из C++)
    public abstract BaseDevice deepCopy();

    // Полиморфизм: вызывает describe() и абстрактный stateLine()
    public void printReport() {
        System.out.println(describe());
        System.out.println("    " + stateLine());
    }
}
