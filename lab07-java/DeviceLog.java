import java.util.ArrayList;
import java.util.List;

// Журнал устройства — вложенный объект (из ЛР 4)
public class DeviceLog {

    private final List<String> entries = new ArrayList<>();

    public DeviceLog() {
    }

    // Конструктор копирования: копирует содержимое (для глубокой копии)
    public DeviceLog(DeviceLog other) {
        this.entries.addAll(other.entries);
    }

    public void add(String entry) {
        entries.add(entry);
    }

    public void printAll() {
        if (entries.isEmpty()) {
            System.out.println("  (журнал пуст)");
            return;
        }
        for (String entry : entries) {
            System.out.println("  [журнал] " + entry);
        }
    }

    public int size() {
        return entries.size();
    }
}
