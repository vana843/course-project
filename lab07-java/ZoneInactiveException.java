// Автоматика в отключённой зоне
public class ZoneInactiveException extends RuntimeException {

    public ZoneInactiveException(String message) {
        super(message);
    }
}
