// Датчик движения: конкретный датчик с типом «движение» и временем удержания.
// Команды управления не принимает (не Switchable) — только публикует показания.
public final class MotionSensor extends Sensor {

    public MotionSensor(String name, int holdTimeSec) {
        super(name, MeasurementType.MOVEMENT, holdTimeSec);
        System.out.println("[MotionSensor] датчик движения \"" + getName()
                + "\" готов к работе");
    }
}
