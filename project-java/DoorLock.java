// Дверной замок — исполнитель. Блокировка — не критичное действие,
// выполняется сразу. Разблокировка — КРИТИЧНОЕ: требует подтверждения,
// без него — отказ. Замок нельзя разблокировать при отключённой зоне
// (это правило проверяет контроллер).
public final class DoorLock extends BaseDevice {

    private boolean locked = true;

    public DoorLock(String name) {
        super(name);
        System.out.println("[DoorLock] замок \"" + getName() + "\" создан (заблокирован)");
    }

    public void lock() {
        locked = true;
        System.out.println("[DoorLock] \"" + getName() + "\" ЗАБЛОКИРОВАН");
    }

    public void unlock(boolean confirmed) {
        // Критичное действие: без подтверждения — отказ.
        if (!confirmed) {
            throw new CommandDeniedException("разблокировка \"" + getName()
                    + "\" — критичное действие, требуется подтверждение: отказ");
        }
        locked = false;
        System.out.println("[DoorLock] \"" + getName()
                + "\" разблокирован (подтверждено пользователем)");
    }

    public boolean isLocked() {
        return locked;
    }

    // Восстановление из файла сохранения (тихо)
    public void restoreLocked(boolean lockedState) {
        locked = lockedState;
    }

    @Override
    public String describe() {
        return "Дверной замок \"" + getName() + "\" — критичное действие требует подтверждения";
    }

    @Override
    public String stateLine() {
        return "[Замок] " + getName() + ": " + (locked ? "ЗАБЛОКИРОВАН" : "разблокирован")
                + ", статус: " + getStatus().ru();
    }
}
