import java.util.ArrayList;

// Абстрактный базовый класс иерархии (из ЛР 4).
// ЛР 5: добавлен final-метод kind() — демонстрация РАННЕГО связывания.
// Курсовой проект: жизненный цикл устройства (DeviceStatus).
public abstract class BaseDevice {

    private static long lastId = 0;
    private static long createdCount = 0;

    protected long id; // не final: восстанавливается из файла сохранения
    protected String name;    private DeviceLog log;
    private DeviceStatus status = DeviceStatus.ACTIVE;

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

    // Для сериализации: нумерация продолжается после загрузки
    public static long getLastId() {
        return lastId;
    }

    public static void setLastId(long value) {
        lastId = value;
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

    public DeviceStatus getStatus() {
        return status;
    }

    public boolean isOperable() {
        return status == DeviceStatus.ACTIVE;
    }

    // Жизненный цикл: активировать / отключить / списать (необратимо)
    public void activate() {
        if (status == DeviceStatus.DECOMMISSIONED) {
            throw new CommandDeniedException(
                    "устройство \"" + name + "\" списано — вернуть его в работу нельзя");
        }
        status = DeviceStatus.ACTIVE;
        System.out.println("[" + name + "] статус: активно");
    }

    public void deactivate() {
        status = DeviceStatus.DISABLED;
        System.out.println("[" + name + "] статус: отключено (можно вернуть в активные)");
    }

    public void decommission() {
        status = DeviceStatus.DECOMMISSIONED; // необратимо: обратно не вернуть
        System.out.println("[" + name + "] статус: списано (необратимо, остаётся в истории)");
    }

    // Команду можно отдать только активному устройству;
    // иначе — CommandDeniedException (отказ логируется контроллером).
    public void ensureOperable() {
        if (!isOperable()) {
            throw new CommandDeniedException("устройство \"" + name + "\" в статусе \""
                    + status.ru() + "\" — команда отклонена");
        }
    }

    // Восстановление статуса из файла сохранения (тихо)
    public void restoreStatus(DeviceStatus newStatus) {
        status = newStatus;
    }

    // Восстановление инвентарного номера: ссылки сценариев сохраняются по id
    public void restoreId(long value) {
        id = value;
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
