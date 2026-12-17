// В зоне нет места (уже 4 устройства)
public class ZoneCapacityException extends RuntimeException {

    public ZoneCapacityException(String message) {
        super(message);
    }
}
