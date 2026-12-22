import java.time.LocalTime;
import java.time.format.DateTimeFormatter;
import java.util.ArrayList;
import java.util.List;

// Журнал: упорядоченная по времени последовательность событий.
// Нельзя редактировать — только пополняется методом add.
public class Journal {

    // Типы событий (из описания: команда пользователя, срабатывание сценария,
    // изменение показания, отказ в действии).
    public enum EventType {
        USER_COMMAND("команда пользователя"),
        SCENARIO_TRIGGERED("срабатывание сценария"),
        READING_CHANGED("изменение показания"),
        ACTION_DENIED("отказ в действии");

        private final String ru;

        EventType(String ru) {
            this.ru = ru;
        }

        public String ru() {
            return ru;
        }
    }

    // Зафиксированный факт: тип + момент времени + описание.
    public record Event(EventType type, String timestamp, String description) {
    }

    private static final DateTimeFormatter TIME =
            DateTimeFormatter.ofPattern("HH:mm:ss");

    private final List<Event> events = new ArrayList<>();

    public static String nowTimestamp() {
        return LocalTime.now().format(TIME);
    }

    public void add(EventType type, String description) {
        // Журнал нельзя редактировать: события только добавляются,
        // порядок по времени сохраняется.
        events.add(new Event(type, nowTimestamp(), description));
    }

    // Восстановление события из файла сохранения (с исходным временем)
    public void restoreEvent(Event event) {
        events.add(event);
    }

    public List<Event> getEvents() {
        return List.copyOf(events);
    }

    public int size() {
        return events.size();
    }

    public void printAll() {
        if (events.isEmpty()) {
            System.out.println("  (журнал пуст)");
            return;
        }
        for (Event event : events) {
            System.out.println("  [" + event.timestamp() + "] " + event.type().ru()
                    + ": " + event.description());
        }
    }
}
