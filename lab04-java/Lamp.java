// Наследник 1. describe() ДОПОЛНЯЕТ метод базового класса (super.describe()).
public class Lamp extends BaseDevice {

    public static final int BRIGHTNESS_MIN = 0;
    public static final int BRIGHTNESS_MAX = 100;

    private boolean on;
    private int brightness;
    private int lastBrightness;

    public Lamp() {
        this("Безымянная лампа", 50); // this(...): вызов другого конструктора того же класса
    }

    // super(...) — конструктор базового класса, всегда первой строкой
    public Lamp(String name, int initialBrightness) {
        super(name);
        this.brightness = (initialBrightness >= BRIGHTNESS_MIN && initialBrightness <= BRIGHTNESS_MAX)
                ? initialBrightness
                : 50;
        this.lastBrightness = this.brightness;
        System.out.println("[Lamp] создана \"" + getName() + "\" (яркость=" + brightness + "%)");
    }

    // Поверхностная копия: журнал общий с оригиналом
    public Lamp(Lamp other) {
        super(other);
        this.on = other.on;
        this.brightness = other.brightness;
        this.lastBrightness = other.lastBrightness;
    }

    public boolean turnOn() {
        if (on) {
            System.out.println("[Lamp] \"" + getName() + "\" уже включена.");
            return false;
        }
        on = true;
        brightness = lastBrightness;
        System.out.println("[Lamp] \"" + getName() + "\" включена (яркость=" + brightness + "%)");
        return true;
    }

    public boolean turnOff() {
        if (!on) {
            System.out.println("[Lamp] \"" + getName() + "\" уже выключена.");
            return false;
        }
        lastBrightness = brightness;
        on = false;
        System.out.println("[Lamp] \"" + getName() + "\" выключена (запомнена яркость=" + lastBrightness + "%)");
        return true;
    }

    public boolean setBrightness(int value) {
        if (!on) {
            System.out.println("[Lamp] ОШИБКА: \"" + getName() + "\" выключена — яркость не меняется.");
            return false;
        }
        if (value < BRIGHTNESS_MIN || value > BRIGHTNESS_MAX) {
            System.out.println("[Lamp] ОШИБКА: яркость " + value + " вне диапазона ["
                    + BRIGHTNESS_MIN + ".." + BRIGHTNESS_MAX + "]. Отклонено.");
            return false;
        }
        brightness = value;
        lastBrightness = value;
        System.out.println("[Lamp] \"" + getName() + "\" яркость = " + brightness + "%");
        return true;
    }

    @Override
    public String stateLine() {
        return "[Лампа] " + getName() + ": " + (on ? "ВКЛ" : "ВЫКЛ") + ", яркость " + brightness + "%";
    }

    // Дополняет метод базового класса вызовом super.describe()
    @Override
    public String describe() {
        return super.describe() + " (лампа)";
    }

    // Поверхностно копирует себя, затем делает журнал собственным
    @Override
    public BaseDevice deepCopy() {
        Lamp copy = new Lamp(this);  // поверхностно: журнал общий
        copy.makeLogOwn();           // глубокая копия журнала
        return copy;
    }

    // Сравнение по содержимому: лампы равны, если совпадает имя устройства
    // (аналог «книги равны, если совпадает ISBN»)
    @Override
    public boolean equals(Object o) {
        if (this == o) return true;
        if (!(o instanceof Lamp other)) return false;
        return getName().equals(other.getName());
    }

    @Override
    public int hashCode() {
        return getName().hashCode();
    }

    // this: передаём текущий объект датчику
    public void pairWith(MotionSensor sensor) {
        System.out.println("[Lamp] связываюсь с датчиком, передаю this...");
        sensor.acceptLamp(this);
    }
}
