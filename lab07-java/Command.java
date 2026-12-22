// ЛР 7: аналог std::variant + std::visit из C++-версии.
// sealed-интерфейс ПЕРЕЧИСЛЯЕТ все допустимые варианты, поэтому компилятор
// проверяет, что switch обработал каждый — как std::visit.
// record — данные каждого варианта (у способа команды свои данные).
public sealed interface Command permits RemoteCommand, VoiceCommand, SensorCommand {
}

// команда с пульта
record RemoteCommand(int buttonCode) implements Command {
}

// команда голосом
record VoiceCommand(String phrase) implements Command {
}

// команда по событию датчика
record SensorCommand(String sensorName) implements Command {
}
