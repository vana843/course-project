// Наследник 2, помечен final: от датчика движения не наследуются (п. 8 задания).
// describe() ЗАМЕНЯЕТ метод базового класса полностью, без super.describe().
public final class MotionSensor extends BaseDevice {

    private boolean motionDetected;

    public MotionSensor(String name) {
        super(name);
        System.out.println("[MotionSensor] создан \"" + getName() + "\"");
    }

    // Поверхностная копия: журнал общий с оригиналом
    public MotionSensor(MotionSensor other) {
        super(other);
        this.motionDetected = other.motionDetected;
    }

    @Override
    public String stateLine() {
        return "[Датчик движения] " + getName() + ": "
                + (motionDetected ? "движение ОБНАРУЖЕНО" : "спокойно");
    }

    // Заменяет describe() полностью. Использует protected-поля id и name
    // напрямую: наследникам они нужны, остальному коду доступ закрыт.
    @Override
    public String describe() {
        return "Датчик движения #" + id + " \"" + name
                + "\" (публикует показания, команды не принимает)";
    }

    @Override
    public BaseDevice deepCopy() {
        MotionSensor copy = new MotionSensor(this); // поверхностно
        copy.makeLogOwn();                          // глубокая копия журнала
        return copy;
    }

    public void detectMotion(boolean detected) {
        motionDetected = detected;
        System.out.println("[MotionSensor] " + getName() + ": "
                + (detected ? "движение обнаружено!" : "движения нет"));
        addLogLine(detected ? "сработал" : "успокоился");
    }

    // Принимает this лампы (передача текущего объекта другому объекту)
    public void acceptLamp(Lamp lamp) {
        System.out.println("[MotionSensor] получил this лампы: \"" + lamp.getName()
                + "\" — теперь я знаю, с какой лампой работать");
        addLogLine("связан с лампой \"" + lamp.getName() + "\"");
    }
}
