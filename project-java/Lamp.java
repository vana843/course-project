import java.util.Objects;

// Наследник 1: МНОЖЕСТВЕННОЕ «наследование» — extends BaseDevice (состояние)
// implements Switchable (контракт) + Comparable (сортировка).
// Курсовой проект: выключенная лампа ЗАПОМИНАЕТ яркость и восстанавливает её
// при включении; команда активна только в статусе «активно».
public class Lamp extends BaseDevice implements Switchable, Comparable<Lamp> {

    public static final int BRIGHTNESS_MIN = 0;
    public static final int BRIGHTNESS_MAX = 100;

    private boolean on;
    private int brightness;
    private int savedBrightness = -1;   // яркость, запомненная при выключении (-1 = не было)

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
        ensureOperable(); // команда только активному устройству
        if (on) {
            System.out.println("[Lamp] \"" + getName() + "\" уже включена.");
            return false;
        }
        on = true;
        // Выключение яркость не теряет: восстанавливается запомненная,
        // а если её не было — берётся целевая от объекта поведения.
        brightness = savedBrightness >= 0 ? savedBrightness : policy.targetBrightness();
        System.out.println("[Lamp] \"" + getName() + "\" включена (яркость=" + brightness + "%)");
        return true;
    }

    @Override
    public boolean turnOff() {
        if (!on) {
            System.out.println("[Lamp] \"" + getName() + "\" уже выключена.");
            return false;
        }
        on = false;
        savedBrightness = brightness; // выключили — яркость ЗАПОМНИЛИ
        System.out.println("[Lamp] \"" + getName() + "\" выключена (яркость запомнена: "
                + savedBrightness + "%)");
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

    // Геттеры для сериализации
    public int getBrightness() {
        return brightness;
    }

    public int getSavedBrightness() {
        return savedBrightness;
    }

    public int getPolicyIndex() {
        return switch (policy.name()) {
            case "Экономичный режим" -> 0;
            case "Стандартный режим" -> 1;
            default -> 2;
        };
    }

    // Восстановление состояния из файла сохранения (тихо)
    public void restoreState(boolean onState, int newBrightness, int newSavedBrightness) {
        on = onState;
        brightness = newBrightness;
        savedBrightness = newSavedBrightness;
    }

    // Правило стало ИСКЛЮЧЕНИЕМ: выключенная лампа -> проверяемое исключение,
    // диапазон -> непроверяемое BrightnessRangeException.
    public void setBrightness(int value) throws DeviceOffException {
        ensureOperable(); // команда только активному устройству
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
