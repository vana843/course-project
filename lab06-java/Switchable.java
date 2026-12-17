// Интерфейс (п. 1 задания): контракт "умеет включаться и выключаться".
// Без префикса I — по соглашению Java (прилагательное/существительное).
public interface Switchable {

    boolean turnOn();

    boolean turnOff();

    boolean isOn();
}
