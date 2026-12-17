// Денежная сумма — счёт за закупку устройств умного дома (п. 2-3 задания).
// В Java НЕТ перегрузки операторов, поэтому арифметика выражена МЕТОДАМИ:
// вместо a + b пишут a.plus(b), вместо price * n — price.times(n).
// Хранит копейки; складывается, умножается на количество, сравнивается.
public class Money implements Comparable<Money> {

    // Аналог закрытых копеек из C++-версии. Модификатор доступа ПО УМОЛЧАНИЮ
    // (package-private): поле видно классам той же «пакетной обители» —
    // это Java-замена механизма friend (см. MoneyPrinter).
    long kopecks;

    public Money(long rubles, long kopecks) {
        this.kopecks = rubles * 100 + kopecks;
    }

    // Составное присваивание (аналог +=): меняет сам объект, возвращает его же
    public Money plusAssign(Money other) {
        kopecks += other.kopecks;
        return this;
    }

    // Бинарный «+» — выражен методом: вместо bill + fee пишут bill.plus(fee)
    public Money plus(Money other) {
        return new Money(0, this.kopecks + other.kopecks);
    }

    // «Умножение на количество» — тоже метод: вместо price * 3 — price.times(3)
    public Money times(int count) {
        return new Money(0, this.kopecks * count);
    }

    // Аналог operator<=> (C++20): одно сравнение задаёт все шесть отношений.
    // В Java роль играет стандартный интерфейс Comparable.
    @Override
    public int compareTo(Money other) {
        return Long.compare(kopecks, other.kopecks);
    }

    @Override
    public boolean equals(Object o) {
        if (this == o) return true;
        if (!(o instanceof Money other)) return false;
        return kopecks == other.kopecks;
    }

    @Override
    public int hashCode() {
        return Long.hashCode(kopecks);
    }

    // Аналог operator<< в C++: печать объекта стандартным средством.
    // System.out.println(money) вызовет toString — перегружать << не нужно.
    @Override
    public String toString() {
        return kopecks / 100 + "," + String.format("%02d", kopecks % 100) + " руб.";
    }
}
