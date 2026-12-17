// Яркость вне допустимого диапазона — непроверяемое исключение
// (наследник RuntimeException): возникает по вине вызывающего кода.
public class BrightnessRangeException extends RuntimeException {

    public BrightnessRangeException(String message) {
        super(message);
    }
}
