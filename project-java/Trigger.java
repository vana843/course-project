// ЛР 7: запись журнала срабатываний датчика.
// record — неизменяемая структура данных: поля, конструктор, equals, hashCode.
public record Trigger(String sensorName, int minutesAgo, boolean handled) {
}
