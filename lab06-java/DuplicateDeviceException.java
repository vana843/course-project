// Это устройство уже стоит в этой зоне
public class DuplicateDeviceException extends RuntimeException {

    public DuplicateDeviceException(String message) {
        super(message);
    }
}
