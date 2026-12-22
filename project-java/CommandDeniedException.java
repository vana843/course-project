// Отказ в команде: нет подтверждения критичного действия, устройство
// списано/отключено, зона отключена при разблокировке замка.
// Непроверяемое (RuntimeException): отказ обрабатывает контроллер.
public class CommandDeniedException extends RuntimeException {

    public CommandDeniedException(String reason) {
        super(reason);
    }
}
