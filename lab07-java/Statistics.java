// ============================================================
// Обобщённый (generic) метод — аналог шаблонной функции Percent
// с концептом Numeric из C++-версии.
// В Java ограничение типа записывается ГРАНИЦЕЙ типового параметра:
// <T extends Number> — «T — наследник Number» (Integer, Double, Long...).
// ============================================================

public final class Statistics {

    private Statistics() {
        // только статические методы
    }

    // Обобщённый метод: T ограничен Number — вызов с String не пройдёт
    // компиляцию (аналог невыполненного концепта в C++).
    public static <T extends Number> double percent(T part, T whole) {
        if (whole.doubleValue() == 0.0) {
            throw new IllegalArgumentException("percent: whole == 0");
        }
        return 100.0 * part.doubleValue() / whole.doubleValue();
    }

    // Вызовы с недопустимыми типами НЕ СКОМПИЛИРУЮТСЯ — граница отклоняет:
    // Statistics.percent("3", "12");   // ошибка: String не наследник Number
    // Statistics.percent(new Object(), new Object());   // и это тоже
}
