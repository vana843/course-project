/**
 * Лампа — устройство умного дома с проверкой правил яркости.
 *
 * ЛР 3, часть 1: перенос класса Lamp с C++ на Java.
 * Отличия от C++: нет заголовочных файлов, один класс — один файл,
 * методы и переменные в camelCase, состояние объекта выводит переопределённый
 * toString(), а не отдельный PrintState().
 */
public class Lamp {

    public static final int BRIGHTNESS_MIN = 0;
    public static final int BRIGHTNESS_MAX = 100;

    private final long id;
    private final String name;
    private boolean on;
    private int brightness;
    private int lastBrightness;

    public Lamp(long id, String name, int initialBrightness) {
        this.id = id;
        this.name = name;

        // Проверка правила: допустимый диапазон яркости
        if (initialBrightness < BRIGHTNESS_MIN || initialBrightness > BRIGHTNESS_MAX) {
            System.out.println("[Лампа] Предупреждение: начальная яркость " + initialBrightness
                    + " вне допустимого диапазона. Установлено значение 50.");
            this.brightness = 50;
            this.lastBrightness = 50;
        } else {
            this.brightness = initialBrightness;
            this.lastBrightness = initialBrightness;
        }
        this.on = false;

        System.out.println("[Лампа] Создана: \"" + name + "\" (id=" + id + ")");
    }

    /**
     * Копирование: новый независимый объект с теми же значениями полей.
     * Нужен для демонстрации разницы «ссылка vs копия» в Main.
     */
    public Lamp(Lamp other) {
        this(other.id, other.name, other.brightness);
        this.on = other.on;
        this.lastBrightness = other.lastBrightness;
        System.out.println("[Лампа] Создана КОПИЯ: \"" + name + "\" (id=" + id + ")");
    }

    public long getId() {
        return id;
    }

    public String getName() {
        return name;
    }

    public boolean isOn() {
        return on;
    }

    public int getBrightness() {
        return brightness;
    }

    public boolean turnOn() {
        if (on) {
            System.out.println("[Лампа] \"" + name + "\" уже включена.");
            return false;
        }

        on = true;
        brightness = lastBrightness;
        System.out.println("[Лампа] \"" + name + "\" включена (яркость=" + brightness + "%)");
        return true;
    }

    public boolean turnOff() {
        if (!on) {
            System.out.println("[Лампа] \"" + name + "\" уже выключена.");
            return false;
        }

        lastBrightness = brightness;
        on = false;
        System.out.println("[Лампа] \"" + name + "\" выключена (запомнена яркость=" + lastBrightness + "%)");
        return true;
    }

    public boolean setBrightness(int value) {
        if (!on) {
            System.out.println("[Лампа] ОШИБКА: нельзя изменить яркость \"" + name
                    + "\" — лампа выключена. Сначала включите её.");
            return false;
        }

        if (value < BRIGHTNESS_MIN || value > BRIGHTNESS_MAX) {
            System.out.println("[Лампа] ОШИБКА: яркость " + value + " вне диапазона ["
                    + BRIGHTNESS_MIN + ".." + BRIGHTNESS_MAX + "] для \"" + name + "\". Отклонено.");
            return false;
        }

        brightness = value;
        lastBrightness = value;
        System.out.println("[Лампа] \"" + name + "\" яркость установлена на " + brightness + "%");
        return true;
    }

    @Override
    public String toString() {
        return "  Лампа[id=" + id + ", название=\"" + name + "\", "
                + (on ? "ВКЛ" : "ВЫКЛ") + ", яркость=" + brightness + "%]";
    }
}
