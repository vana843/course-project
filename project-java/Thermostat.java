// Второй реализатор интерфейса Switchable: термостат — тоже исполнитель.
public class Thermostat extends BaseDevice implements Switchable {

    public static final int TARGET_MIN = 16;
    public static final int TARGET_MAX = 30;

    private boolean on;
    private int target = 22;

    public Thermostat(String name) {
        super(name);
        System.out.println("[Thermostat] создан \"" + getName() + "\" (цель=" + target + "°C)");
    }

    @Override
    public boolean turnOn() {
        ensureOperable(); // команда только активному устройству
        if (on) {
            System.out.println("[Thermostat] \"" + getName() + "\" уже работает.");
            return false;
        }
        on = true;
        System.out.println("[Thermostat] \"" + getName() + "\" включён, греет до " + target + "°C");
        return true;
    }

    @Override
    public boolean turnOff() {
        if (!on) {
            System.out.println("[Thermostat] \"" + getName() + "\" уже выключен.");
            return false;
        }
        on = false;
        System.out.println("[Thermostat] \"" + getName() + "\" выключен");
        return true;
    }

    @Override
    public boolean isOn() {
        return on;
    }

    // Правило стало ИСКЛЮЧЕНИЕМ: температура вне [16..30] -> BrightnessRangeException
    public void setTarget(int value) {
        ensureOperable(); // команда только активному устройству
        if (value < TARGET_MIN || value > TARGET_MAX) {
            throw new BrightnessRangeException("целевая температура " + value
                    + "°C вне диапазона [" + TARGET_MIN + ".." + TARGET_MAX + "] для \""
                    + getName() + "\"");
        }
        target = value;
        System.out.println("[Thermostat] \"" + getName() + "\" целевая температура = " + value + "°C");
    }

    public int getTarget() {
        return target;
    }

    // Восстановление из файла сохранения (тихо)
    public void restoreTarget(int value) {
        target = value;
    }

    @Override
    public String stateLine() {
        return "[Термостат] " + getName() + ": " + (on ? "греет до " + target + "°C" : "выключен");
    }

    @Override
    public String describe() {
        return "Термостат \"" + getName() + "\" — цель " + target + "°C";
    }
}
