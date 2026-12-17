// Команда выключенному устройству — проверяемое исключение
// (наследник Exception): компилятор требует перехватить его или
// объявить в сигнатуре метода throws.
public class DeviceOffException extends Exception {

    public DeviceOffException(String message) {
        super(message);
    }
}
