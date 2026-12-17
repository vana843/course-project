import java.io.IOException;
import java.io.PrintWriter;

/**
 * Журнал событий умного дома.
 *
 * Демонстрация освобождения ресурса БЕЗ деструктора: класс реализует
 * AutoCloseable и используется в try-with-resources (в C# аналогичную роль
 * играют IDisposable и using). close() вызывается автоматически при выходе
 * из блока — в том числе при исключении.
 */
public class EventLog implements AutoCloseable {

    private final String fileName;
    private final PrintWriter writer;

    public EventLog(String fileName) throws IOException {
        this.fileName = fileName;
        this.writer = new PrintWriter(fileName, "UTF-8");
        System.out.println("[Журнал] Открыт файл: " + fileName + " (ресурс занят)");
    }

    public void log(String message) {
        writer.println(message);
        writer.flush();
        System.out.println("[Журнал] Записано: " + message);
    }

    /**
     * Вызывается автоматически при выходе из try-with-resources.
     * По выводу программы видно: ресурс освобождён при выходе из блока.
     */
    @Override
    public void close() {
        writer.close();
        System.out.println("[Журнал] Ресурс освобождён: файл " + fileName + " закрыт");
    }
}
