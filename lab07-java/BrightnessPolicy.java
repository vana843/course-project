// Объект поведения (п. 6 задания): правило выбора яркости при включении лампы.
public interface BrightnessPolicy {

    int targetBrightness();

    String name();
}

// Реализация 1: экономичный режим
class EcoBrightness implements BrightnessPolicy {

    @Override
    public int targetBrightness() {
        return 30;
    }

    @Override
    public String name() {
        return "Экономичный режим";
    }
}

// Реализация 2: стандартный режим
class StandardBrightness implements BrightnessPolicy {

    @Override
    public int targetBrightness() {
        return 60;
    }

    @Override
    public String name() {
        return "Стандартный режим";
    }
}
