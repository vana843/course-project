// Наследник 2, final. НЕ реализует Switchable — датчик движением не управляет:
// на нём видна работа instanceof (проверка типа во время выполнения).
public final class MotionSensor extends BaseDevice {

    private boolean motionDetected;

    public MotionSensor(String name) {
        super(name);
        System.out.println("[MotionSensor] создан \"" + getName() + "\"");
    }

    @Override
    public String stateLine() {
        return "[Датчик движения] " + getName() + ": "
                + (motionDetected ? "движение ОБНАРУЖЕНО" : "спокойно");
    }

    // Заменяет describe() полностью
    @Override
    public String describe() {
        return "Датчик движения \"" + getName()
                + "\" — публикует показания, команды управления не принимает";
    }

    public void detectMotion(boolean detected) {
        motionDetected = detected;
        System.out.println("[MotionSensor] " + getName() + ": "
                + (detected ? "движение обнаружено!" : "движения нет"));
        addLogLine(detected ? "сработал" : "успокоился");
    }
}
