// Аналог дружественного operator<< из C++-версии.
// В Java friend НЕТ. Ближайшая замена — доступ на уровне пакета:
// поле kopecks класса Money объявлено без модификатора (package-private),
// поэтому класс ТЕМ ЖЕ ПАКЕТОМ читает его напрямую, минуя методы.
public final class MoneyPrinter {

    private MoneyPrinter() {
        // только статические методы
    }

    // Печатает счёт, имея доступ к закрытым копейкам напрямую
    public static void print(Money money) {
        long rubles = money.kopecks / 100;          // прямой доступ к полю
        long rest = money.kopecks % 100;            // без геттера — «по-дружески»
        System.out.println("    [MoneyPrinter] к оплате: " + rubles + " руб. "
                + String.format("%02d", rest) + " коп. (итого " + money + ")");
    }
}
