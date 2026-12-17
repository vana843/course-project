import java.util.Objects;

// Наследник 1: МНОЖЕСТВЕННОЕ «наследование» — extends BaseDevice (состояние)
// implements Switchable (контракт). Реализует и стандартный Comparable.
// final-методы интерфейса/класса в Java не нужны — Comparable задаёт порядок.
public class Lamp extends BaseDevice implements Switchable, Comparable<Lamp> {

    public static final int BRIGHTNESS_MIN = 0;
    public static final int BRIGHTNESS_MAX = 100;

    private boolean on;
    private int brightness;

    // Объект поведения (п. 6 задания): лампа не решает сама, какой яркости
    // включаться, — поручает это политике. Подменили политику — изменилось поведение.
    private BrightnessPolicy policy;

    // Статическое конфигурирование: политика задаётся при создании лампы
    public Lamp(String name, BrightnessPolicy policy) {
        super(name);
        this.policy = policy;
        System.out.println("[Lamp] создана \"" + getName() + "\" (режим: " + policy.name() + ")");
    }

    // Контракт Switchable
    @Override
    public boolean turnOn() {
        if (on) {
            System.out.println("[Lamp] \"" + getName() + "\" уже включена.");
            return false;
        }
        on = true;
        brightness = policy.targetBrightness(); // поведение = объект политики
        System.out.println("[Lamp] \"" + getName() + "\" включена по правилу \"" + policy.name()
                + "\" (яркость=" + brightness + "%)");
        return true;
    }

    @Override
    public boolean turnOff() {
        if (!on) {
            System.out.println("[Lamp] \"" + getName() + "\" уже выключена.");
            return false;
        }
        on = false;
        System.out.println("[Lamp] \"" + getName() + "\" выключена");
        return true;
    }

    @Override
    public boolean isOn() {
        return on;
    }

    // Динамическое конфигурирование: политика меняется во время работы
    public void setPolicy(BrightnessPolicy policy) {
        this.policy = policy;
        System.out.println("[Lamp] новый режим: \"" + policy.name() + "\"");
    }

    public String policyName() {
        return policy.name();
    }

    // Правило стало ИСКЛЮЧЕНИЕМ: выключенная лампа -> проверяемое исключение
    // (DeviceOffException extends Exception — обязателен throws/catch),
    // диапазон -> непроверяемое BrightnessRangeException.
    public void setBrightness(int value) throws DeviceOffException {
        if (!on) {
            throw new DeviceOffException("устройство \"" + getName()
                    + "\" выключено — команда отклонена");
        }
        if (value < BRIGHTNESS_MIN || value > BRIGHTNESS_MAX) {
            throw new BrightnessRangeException("яркость " + value + " вне диапазона ["
                    + BRIGHTNESS_MIN + ".." + BRIGHTNESS_MAX + "] для \"" + getName() + "\"");
        }
        brightness = value;
        System.out.println("[Lamp] \"" + getName() + "\" яркость = " + value + "%");
    }

    // РАННЕЕ связывание: final-метод kind() объявлен в BaseDevice и в наследниках
    // НЕ переопределяется — в Java это запрещено. Поэтому вызов ref.kind() через
    // ссылку на BaseDevice всегда выполняет версию базы: разрешение при компиляции.

    // ПОЗДНЕЕ связывание: дополняет метод базового класса
    @Override
    public String describe() {
        return super.describe() + " (лампа, режим \"" + policy.name() + "\")";
    }

    @Override
    public String stateLine() {
        return "[Лампа] " + getName() + ": " + (on ? "ВКЛ" : "ВЫКЛ") + ", яркость " + brightness
                + "% (режим \"" + policy.name() + "\")";
    }

    // Стандартный интерфейс языка: упорядочивание ламп по имени
    @Override
    public int compareTo(Lamp other) {
        return getName().compareTo(other.getName());
    }

    @Override
    public boolean equals(Object o) {
        if (this == o) return true;
        if (!(o instanceof Lamp other)) return false;
        return getId() == other.getId();
    }

    @Override
    public int hashCode() {
        return Long.hashCode(getId());
    }
}
