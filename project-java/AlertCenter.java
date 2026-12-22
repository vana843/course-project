import java.util.ArrayList;
import java.util.List;
import java.util.function.Function;

// ЛР 7: центр автоматизации — аналог AlertCenter из C++-версии.
// Поведение (реакция на срабатывание) хранится в поле Function<Trigger, String>
// и задаётся лямбдой; поведение можно заменить другой лямбдой.
public class AlertCenter {

    private final int alertThresholdMin = 60; // срабатывание старше — тревога
    private final List<Trigger> triggers = new ArrayList<>();
    private Function<Trigger, String> reaction;

    public void setReaction(Function<Trigger, String> reaction) {
        this.reaction = reaction;
    }

    public void addTrigger(Trigger trigger) {
        triggers.add(trigger);
    }

    public String react(Trigger trigger) {
        return reaction.apply(trigger);
    }

    // ЛР 7: anyMatch — есть ли непринятая тревога (порог читается в лямбде)
    public boolean needsAlert() {
        return triggers.stream()
                .anyMatch(t -> t.minutesAgo() > alertThresholdMin && !t.handled());
    }

    // ЛР 7: count_if стал потоком: filter(...).count()
    public long countStale() {
        return triggers.stream()
                .filter(t -> t.minutesAgo() > alertThresholdMin)
                .count();
    }

    public List<Trigger> getTriggers() {
        return List.copyOf(triggers);
    }
}
