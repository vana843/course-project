// Состояние жизненного цикла сценария:
// черновик -> активен -> сработал -> отключён (из «отключён» можно в «активен»).
public enum ScenarioState {
    DRAFT("черновик"),
    ACTIVE("активен"),
    FIRED("сработал"),
    DISABLED("отключён");

    private final String ru;

    ScenarioState(String ru) {
        this.ru = ru;
    }

    public String ru() {
        return ru;
    }
}
