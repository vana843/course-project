import java.util.ArrayList;
import java.util.List;

// ============================================================
// Обобщённый класс (п. 5 задания): каталог устройств умного дома.
// Ограничение <T extends BaseDevice> — Java-аналог
// requires std::derived_from<T, BaseDevice> из C++-версии.
// ============================================================

public class Catalog<T extends BaseDevice> {

    private final String name;
    private final List<T> items = new ArrayList<>();

    public Catalog(String name) {
        this.name = name;
    }

    public void add(T item) {
        items.add(item);
    }

    public int size() {
        return items.size();
    }

    // Тип известен точно: возвращает T, без instanceof —
    // выигрыш обобщений перед хранением через базу
    public T get(int index) {
        return items.get(index); // get проверяет границы
    }

    public String getName() {
        return name;
    }

    // Сколько устройств каталога — исполнителей (Switchable)
    public int countSwitchable() {
        int count = 0;
        for (T item : items) {
            if (item instanceof Switchable) {
                count++;
            }
        }
        return count;
    }

    // Отдать всё, остаться пустым
    public List<T> releaseAll() {
        List<T> released = new ArrayList<>(items);
        items.clear();
        return released;
    }

    // ОБОБЩЁННЫЙ МЕТОД: свой параметр U, помимо параметра класса T.
    // Перенять все устройства из каталога наследников U (U должен быть
    // наследником T — иначе не скомпилируется: U extends T не выполнится).
    public <U extends T> void takeAll(Catalog<U> other) {
        for (U item : other.releaseAll()) {
            items.add(item);
        }
    }
}
