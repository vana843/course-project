#include "base_device.hpp"
#include "brightness_policy.hpp"
#include "controller.hpp"
#include "door_lock.hpp"
#include "exceptions.hpp"
#include "house.hpp"
#include "journal.hpp"
#include "lamp.hpp"
#include "motion_sensor.hpp"
#include "scenario.hpp"
#include "thermostat.hpp"

#include <iostream>
#include <limits>
#include <memory>
#include <sstream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

namespace
{

// Ввод из консоли: строка целиком (в именах устройств есть пробелы)
std::string AskLine(const std::string& prompt)
{
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line))   // конец ввода — корректный выход
    {
        return "0";
    }
    if (!line.empty() && line.back() == '\r')
    {
        line.pop_back();                 // срезаем '\r' из CRLF-ввода
    }
    return line;
}

int AskInt(const std::string& prompt)
{
    while (true)
    {
        const std::string line = AskLine(prompt);
        std::istringstream stream{ line };
        int value = 0;
        if (stream >> value)
        {
            return value;
        }
        if (!std::cin)                   // ввод закончился — не зацикливаемся
        {
            return 0;
        }
        std::cout << "  введите число\n";
    }
}

} // namespace

int main()
{
    using namespace smarthome;

#ifdef _WIN32
    // UTF-8 консоль без дочернего процесса: system("chcp") порождал бы cmd,
    // который при перенаправленном вводе съедал бы stdin
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    std::cout << "========== КУРСОВОЙ ПРОЕКТ: СИСТЕМА «УМНЫЙ ДОМ» ==========\n\n";

    // Основной сценарий, шаг 1: регистрация дома и разбиение на зоны.
    // Если сохранение есть — состояние восстанавливается из файла,
    // иначе — новая регистрация: дом и две зоны по умолчанию.
    House house("Коттедж на холме");
    Journal journal;
    Controller controller(house, journal);

    const std::string saveFile = "smart_home.txt";
    if (!controller.Load(saveFile))
    {
        house.AddZone("Гостиная");
        house.AddZone("Прихожая");
        std::cout << "Новая регистрация: дом и зоны созданы. Устройств пока нет —\n"
                  << "добавьте их через пункт 2 меню, затем создайте сценарии (пункт 4).\n"
                  << "При выходе состояние сохранится в " << saveFile
                  << " и восстановится при следующем запуске.\n";
    }

    while (true)
    {
        std::cout
            << "\n========== МЕНЮ ==========\n"
            << " 1 — статус зон\n"
            << " 2 — добавить устройство\n"
            << " 3 — ручная команда устройству\n"
            << " 4 — создать сценарий автоматизации\n"
            << " 5 — жизненный цикл устройства (вкл/выкл/списать)\n"
            << " 6 — сымитировать срабатывание датчика\n"
            << " 7 — запустить тик автоматики (главный цикл)\n"
            << " 8 — включить/отключить сценарий\n"
            << " 9 — журнал событий\n"
            << "10 — сценарии и датчики\n"
            << "11 — сохранить состояние\n"
            << " 0 — выход\n";

        const int choice = AskInt("> ");
        if (choice == 0)
        {
            // Автосохранение при выходе: состояние живёт между запусками
            if (controller.Save(saveFile))
            {
                std::cout << "Состояние сохранено в " << saveFile << "\n";
            }
            else
            {
                std::cout << "Не удалось сохранить состояние!\n";
            }
            break;
        }
        if (choice == 11)
        {
            std::cout << (controller.Save(saveFile)
                              ? "Состояние сохранено в " + saveFile + "\n"
                              : "Не удалось сохранить состояние!\n");
        }

        try
        {
            switch (choice)
            {
            case 1: // статус зон
            {
                house.PrintInfo();
                break;
            }
            case 2: // добавить устройство
            {
                std::cout << "  тип: 1 — лампа, 2 — термостат, 3 — датчик движения, 4 — замок\n";
                const int type = AskInt("  тип устройства: ");
                const std::string name = AskLine("  имя устройства: ");
                controller.PrintZones(); // показываем зоны — выбираешь номер из списка
                const int zoneIndex = AskInt("  номер зоны из списка: ");
                if (zoneIndex < 0 || zoneIndex >= static_cast<int>(controller.GetZoneCount()))
                {
                    std::cout << "  зоны с таким номером нет — устройство не добавлено\n";
                    break;
                }

                switch (type)
                {
                case 1:
                {
                    std::cout << "  режим: 1 — экономичный, 2 — стандартный, 3 — максимальный\n";
                    const int mode = AskInt("  режим: ");
                    std::unique_ptr<IBrightnessPolicy> policy;
                    if (mode == 1)
                        policy = std::make_unique<EcoBrightnessPolicy>();
                    else if (mode == 2)
                        policy = std::make_unique<StandardBrightnessPolicy>();
                    else
                        policy = std::make_unique<BrightBrightnessPolicy>();
                    controller.AddDevice(std::make_shared<Lamp>(name, std::move(policy)), zoneIndex);
                    break;
                }
                case 2:
                    controller.AddDevice(std::make_shared<Thermostat>(name), zoneIndex);
                    break;
                case 3:
                {
                    const int hold = AskInt("  время удержания, с: ");
                    controller.AddSensor(name, MeasurementType::Movement, hold, zoneIndex);
                    break;
                }
                case 4:
                    controller.AddDevice(std::make_shared<DoorLock>(name), zoneIndex);
                    break;
                default:
                    std::cout << "  неизвестный тип\n";
                }
                break;
            }
            case 3: // ручная команда
            {
                if (!controller.HasDevices())
                {
                    std::cout << "  устройств нет — сначала добавьте их (пункт 2)\n";
                    break;
                }
                controller.PrintDevices(); // устройства с id — выбираешь из списка
                std::cout
                    << "  действие: 1 — включить, 2 — выключить, "
                    << "3 — яркость лампы, 4 — разблокировать замок\n";
                const int action = AskInt("  действие: ");
                const std::uint64_t id = static_cast<std::uint64_t>(AskInt("  id устройства из списка: "));
                switch (action)
                {
                case 1:
                    controller.ExecuteManual(id, ScenarioAction::Kind::TurnOn, true, -1);
                    break;
                case 2:
                    controller.ExecuteManual(id, ScenarioAction::Kind::TurnOff, true, -1);
                    break;
                case 3:
                {
                    const int value = AskInt("  яркость 0..100: ");
                    controller.ExecuteManual(id, ScenarioAction::Kind::SetBrightness, true, value);
                    break;
                }
                case 4:
                {
                    std::cout << "  критичное действие: введите подтверждение (1 — да): ";
                    const int confirm = AskInt("  подтверждение: ");
                    controller.ExecuteManual(id, ScenarioAction::Kind::Unlock, confirm == 1, -1);
                    break;
                }
                default:
                    std::cout << "  неизвестное действие\n";
                }
                break;
            }
            case 4: // создать сценарий
            {
                if (!controller.HasSensors())
                {
                    std::cout << "  датчиков пока нет — сценарий не с чем связать.\n"
                              << "  Сначала добавьте датчик: пункт 2, тип 3 (датчик движения).\n";
                    break;
                }
                const std::string name = AskLine("  имя сценария: ");
                if (controller.ScenarioNameExists(name))
                {
                    std::cout << "  сценарий с таким именем уже есть — новое правило не создано.\n"
                              << "  Посмотреть список: пункт 10, включить/отключить: пункт 8.\n";
                    break;
                }
                const int priority = AskInt("  приоритет (число, выше = важнее): ");
                controller.PrintSensors(); // датчики с индексами — выбираешь из списка
                const int sensorIndex = AskInt("  датчик-триггер [индекс из списка]: ");
                if (sensorIndex < 0 || sensorIndex >= static_cast<int>(controller.GetSensorCount()))
                {
                    std::cout << "  датчика с таким индексом нет — сценарий не создан\n";
                    break;
                }
                const int fromHour = AskInt("  окно расписания: с часа ");
                const int toHour = AskInt("  по час (не включительно): ");
                auto& scenario = controller.AddScenario(name, priority, sensorIndex, fromHour, toHour);
                (void)scenario;
                while (AskInt("  добавить действие? (1 — да, 0 — нет): ") == 1)
                {
                    controller.PrintDevices(); // исполнители с id — выбираешь из списка
                    std::cout << "  действие: 1 — включить, 2 — выключить, 3 — разблокировать замок\n";
                    const int kind = AskInt("  действие: ");
                    const int deviceId = AskInt("  id исполнителя из списка: ");
                    const auto kindEnum = kind == 1 ? ScenarioAction::Kind::TurnOn
                                          : kind == 2 ? ScenarioAction::Kind::TurnOff
                                                      : ScenarioAction::Kind::Unlock;
                    controller.AddScenarioAction(controller.GetScenarioCount() - 1, kindEnum,
                                                 static_cast<std::uint64_t>(deviceId));
                }
                if (AskInt("  активировать сценарий сейчас? (1 — да): ") == 1)
                {
                    controller.ActivateScenario(controller.GetScenarioCount() - 1);
                }
                break;
            }
            case 5: // жизненный цикл устройства
            {
                if (!controller.HasDevices())
                {
                    std::cout << "  устройств нет — сначала добавьте их (пункт 2)\n";
                    break;
                }
                controller.PrintDevices(); // устройства с id — выбираешь из списка
                const std::uint64_t id = static_cast<std::uint64_t>(AskInt("  id устройства из списка: "));
                std::cout << "  действие: 1 — активировать, 2 — отключить, 3 — списать (необратимо)\n";
                const int action = AskInt("  действие: ");
                if (auto device = controller.FindDevice(id); device != nullptr)
                {
                    switch (action)
                    {
                    case 1: device->Activate(); break;
                    case 2: device->Deactivate(); break;
                    case 3: device->Decommission(); break;
                    default: std::cout << "  неизвестное действие\n";
                    }
                }
                else
                {
                    std::cout << "  устройство #" << id << " не найдено\n";
                }
                break;
            }
            case 6: // сымитировать срабатывание датчика
            {
                if (!controller.HasSensors())
                {
                    std::cout << "  датчиков нет — сначала добавьте (пункт 2, тип 3)\n";
                    break;
                }
                controller.PrintSensors(); // датчики с индексами — выбираешь из списка
                const int sensorIndex = AskInt("  индекс датчика из списка: ");
                const std::string value = AskLine("  значение показания: ");
                controller.SimulateSensor(sensorIndex, value);
                break;
            }
            case 7: // тик автоматики
            {
                const int hour = AskInt("  текущий час суток (0-23): ");
                controller.RunAutomationTick(hour);
                break;
            }
            case 8: // вкл/выкл сценарий
            {
                if (controller.GetScenarioCount() == 0)
                {
                    std::cout << "  сценариев нет — сначала создайте (пункт 4)\n";
                    break;
                }
                controller.PrintScenarios(); // сценарии с номерами — выбираешь из списка
                const int index = AskInt("  номер сценария из списка: ");
                std::cout << "  действие: 1 — активировать, 2 — отключить\n";
                const int action = AskInt("  действие: ");
                controller.ChangeScenario(static_cast<std::size_t>(index),
                                          action == 1);
                break;
            }
            case 9: // журнал
            {
                std::cout << "=== Журнал событий (" << journal.Size() << ") ===\n";
                journal.PrintAll();
                break;
            }
            case 10: // сценарии и датчики
            {
                std::cout << "=== Сценарии ===\n";
                controller.PrintScenarios();
                std::cout << "=== Датчики ===\n";
                controller.PrintSensors();
                break;
            }
            default:
                std::cout << "  неизвестный пункт\n";
            }
        }
        catch (const std::exception& error)
        {
            std::cout << "  [ошибка] " << error.what() << "\n";
            journal.Add(EventType::ActionDenied, error.what());
        }
    }

    std::cout << "\n========== ЗАВЕРШЕНИЕ РАБОТЫ ==========\n";
    return 0;
}
