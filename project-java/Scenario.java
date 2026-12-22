import java.util.ArrayList;
import java.util.List;

// Действие сценария: команда исполнителю.
final class ScenarioAction {

    enum Kind {
        TURN_ON("включить"),
        TURN_OFF("выключить"),
        UNLOCK("разблокировать"),
        SET_BRIGHTNESS("задать яркость");

        private final String ru;

        Kind(String ru) {
            this.ru = ru;
        }

        public String ru() {
            return ru;
        }
    }

    final Kind kind;
    final BaseDevice target; // исполнитель

    ScenarioAction(Kind kind, BaseDevice target) {
        this.kind = kind;
        this.target = target;
    }

    public Kind kind() {
        return kind;
    }

    public BaseDevice target() {
        return target;
    }
}

// Сценарий — правило автоматизации «если условие, то действия»:
// условие — показание датчика внутри окна расписания, действия — команды
// исполнителям. У сценария есть приоритет (разрешает конфликты) и состояние.
public class Scenario {

    private final String name;
    private final int priority;              // выше — важнее
    private ScenarioState state = ScenarioState.DRAFT;
    private final Sensor sensor;             // датчик-триггер условия
    private final int fromHour;              // окно расписания [from; to)
    private final int toHour;
    private final List<ScenarioAction> actions = new ArrayList<>();

    public Scenario(String name, int priority, Sensor sensor, int fromHour, int toHour) {
        this.name = name;
        this.priority = priority;
        this.sensor = sensor;
        this.fromHour = fromHour;
        this.toHour = toHour;
        System.out.println("[Scenario] создан \"" + name + "\" (приоритет " + priority
                + ", окно " + fromHour + ":00-" + toHour + ":00, датчик \""
                + sensor.getName() + "\") — статус: черновик");
    }

    public void addAction(ScenarioAction action) {
        actions.add(action);
        System.out.println("[Scenario] \"" + name + "\": действие «" + action.kind.ru()
                + "» → \"" + action.target.getName() + "\"");
    }

    // Жизненный цикл: черновик/отключён -> активен; активен -> отключён
    public void activate() {
        state = ScenarioState.ACTIVE;
        System.out.println("[Scenario] \"" + name + "\" активирован");
    }

    public void disable() {
        state = ScenarioState.DISABLED;
        System.out.println("[Scenario] \"" + name + "\" отключён");
    }

    public String getName() {
        return name;
    }

    public int getPriority() {
        return priority;
    }

    public ScenarioState getState() {
        return state;
    }

    public Sensor getSensor() {
        return sensor;
    }

    public List<ScenarioAction> getActions() {
        return List.copyOf(actions);
    }

    public boolean inWindow(int hour) {
        return hour >= fromHour && hour < toHour;
    }

    public int getFromHour() {
        return fromHour;
    }

    public int getToHour() {
        return toHour;
    }

    public void setState(ScenarioState newState) { // Fired -> Active
        state = newState;
    }
}
