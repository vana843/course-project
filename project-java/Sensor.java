import java.time.LocalTime;
import java.time.format.DateTimeFormatter;

// Тип измеряемой величины — АТРИБУТ датчика, а не отдельное понятие
// (по описанию области подклассы датчиков не заводятся).
enum MeasurementType {
    MOVEMENT("движение"),
    TEMPERATURE("температура"),
    LIGHT("освещённость"),
    DOOR_OPEN("открытие двери");

    private final String ru;

    MeasurementType(String ru) {
        this.ru = ru;
    }

    public String ru() {
        return ru;
    }
}

// Датчик: только ИЗМЕРЯЕТ и публикует значения; команды управления к нему
// не применяются (у датчика нет ни turnOn, ни execute).
public abstract class Sensor extends BaseDevice {

    private final MeasurementType type;
    private final int holdTimeSec;           // параметр: время удержания
    private String lastReading = "нет данных";

    protected Sensor(String name, MeasurementType type, int holdTimeSec) {
        super(name);
        this.type = type;
        this.holdTimeSec = holdTimeSec;
        System.out.println("[Sensor] создан \"" + getName() + "\" (тип: " + type.ru()
                + ", удержание " + holdTimeSec + " с)");
    }

    public MeasurementType getType() {
        return type;
    }

    public int getHoldTimeSec() {
        return holdTimeSec;
    }

    public String getLastReading() {
        return lastReading;
    }

    // Восстановление последнего показания из файла сохранения (тихо)
    public void restoreLastReading(String value) {
        lastReading = value;
    }

    // Публикует показание: пара «значение + момент времени».
    // Журнал обновляет контроллер (событие «изменение показания»).
    public Reading publishReading(String value) {
        lastReading = value;
        return new Reading(value, LocalTime.now().format(DateTimeFormatter.ofPattern("HH:mm:ss")));
    }

    @Override
    public String stateLine() {
        return "[Датчик] " + getName() + " (" + type.ru() + "): " + lastReading
                + ", статус: " + getStatus().ru();
    }
}
