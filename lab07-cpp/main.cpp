#include "base_device.hpp"
#include "automation.hpp"
#include "brightness_policy.hpp"
#include "exceptions.hpp"
#include "house.hpp"
#include "iswitchable.hpp"
#include "lamp.hpp"
#include "money.hpp"
#include "motion_sensor.hpp"
#include "thermostat.hpp"
#include "zone.hpp"

#include <algorithm>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <memory>
#include <ranges>
#include <string>
#include <vector>

int main()
{
    using namespace smarthome;

    system("chcp 65001 > nul");

    std::cout << "========== ЛР 7, ЧАСТЬ 1: КОНТЕЙНЕРЫ, АЛГОРИТМЫ И ЛЯМБДЫ (C++20) ==========\n";

    // ============================================================
    // 1. КОНТЕЙНЕРЫ
    // ============================================================
    std::cout << "\n--- std::vector: склад устройств (базовый + производные классы) ---\n";
    // хранятся умные указатели на БАЗОВЫЙ класс: и лампа, и датчик,
    // и термостат — в одном контейнере; new/delete не нужны,
    // вектор владеет объектами и уничтожит их сам
    std::vector<std::unique_ptr<BaseDevice>> storage;
    storage.push_back(std::make_unique<Lamp>("Свет в гостиной",
                                             std::make_unique<StandardBrightnessPolicy>()));
    storage.push_back(std::make_unique<MotionSensor>("Датчик движения в прихожей"));
    storage.push_back(std::make_unique<Thermostat>("Термостат в спальне"));
    storage.push_back(
        std::make_unique<Lamp>("Ночник на кухне", std::make_unique<EcoBrightnessPolicy>()));

    // operator<< знает только BaseDevice, но печатает настоящий тип:
    // внутри — виртуальный Describe() (позднее связывание из ЛР 5)
    for (const auto& device : storage)
    {
        std::cout << "  " << *device << "\n";
    }

    std::cout << "\n--- std::array: тариф за час работы по режимам яркости ---\n";
    // три режима — всегда три значения; размер известен при компиляции
    for (std::size_t i = 0; i < HOURLY_RATE.size(); ++i)
    {
        std::cout << "  режим " << i << ": " << HOURLY_RATE[i] << " в час\n";
    }

    std::cout << "\n--- std::list: очередь заявок в сервис ---\n";
    // заявки добавляются в конец, а забирают готовые из СЕРЕДИНЫ —
    // поэтому список, а не вектор (вставка/удаление без сдвига элементов)
    std::list<std::string> serviceQueue{"Свет в гостиной", "Термостат в спальне",
                                        "Датчик движения в прихожей", "Ночник на кухне"};
    printAll(serviceQueue); // обобщённая лямбда печатает и список тоже

    std::cout << "\n--- std::map: счётчик часов работы по имени устройства ---\n";
    // справочник «ключ — значение»: поиск по имени O(log n),
    // обход идёт в порядке ключей (по алфавиту)
    std::map<std::string, int> workHours{
        { "Термостат в спальне", 720 },
        { "Свет в гостиной", 180 },
        { "Ночник на кухне", 3000 },
    };
    workHours["Датчик движения в прихожей"] = 24; // нового ключа не было — создан
    for (const auto& [name, hours] : workHours)   // структурное связывание
    {
        std::cout << "  " << name << ": " << hours << " ч\n";
    }

    // ============================================================
    // 2. АЛГОРИТМЫ (условия и сравнения — ЛЯМБДАМИ)
    // ============================================================
    std::cout << "\n--- std::ranges::sort: склад по имени (сравнение — лямбда) ---\n";
    std::ranges::sort(storage, [](const auto& left, const auto& right) {
        return left->GetName() < right->GetName();
    });
    for (const auto& device : storage)
    {
        std::cout << "  " << device->GetName() << "\n";
    }

    std::cout << "\n--- find_if: найти датчик ---\n";
    auto found = std::ranges::find_if(storage, [](const auto& device) {
        return device->GetName().starts_with("Датчик");
    });
    if (found != storage.end())
    {
        // итератор -> unique_ptr -> объект
        std::cout << "  найдено: " << **found << "\n";
    }

    std::cout << "\n--- max_element с ПРОЕКЦИЕЙ: самый свежий инвентарный номер ---\n";
    auto newest = std::ranges::max_element(
        storage, {}, [](const auto& device) { return device->GetId(); });
    std::cout << "  последним зарегистрировано: \"" << (*newest)->GetName() << "\" (#"
              << (*newest)->GetId() << ")\n";

    // ============================================================
    // ЖУРНАЛ СОБЫТИЙ: копирование, удаление, проверка
    // ============================================================
    std::cout << "\n--- Журнал срабатываний датчиков ---\n";
    std::vector<Trigger> triggers{
        { "Датчик движения в прихожей", 5, false },
        { "Датчик движения в прихожей", 70, true },
        { "Датчик в кладовке", 40, false },
        { "Датчик движения в прихожей", 120, false },
    };
    for (const auto& t : triggers)
    {
        std::cout << "  " << t.sensorName << " (" << t.minutesAgo << " мин назад, "
                  << (t.handled ? "обработано" : "не обработано") << ")\n";
    }

    std::cout << "\n--- min_element/max_element: давнее и свежее срабатывание ---\n";
    // вместо сравнения-лямбды — проекция: какое поле сравнивать
    const auto oldest = std::ranges::max_element(triggers, {}, &Trigger::minutesAgo);
    const auto freshest = std::ranges::min_element(triggers, {}, &Trigger::minutesAgo);
    std::cout << "  давнее всего сработал: " << oldest->sensorName << " (" << oldest->minutesAgo
              << " мин назад)\n";
    std::cout << "  только что:            " << freshest->sensorName << " ("
              << freshest->minutesAgo << " мин назад)\n";

    std::cout << "\n--- copy_if: необработанные срабатывания — в отдельный вектор ---\n";
    std::vector<Trigger> unhandled;
    std::ranges::copy_if(triggers, std::back_inserter(unhandled),
                         [](const Trigger& t) { return !t.handled; });
    std::cout << "  необработанных: " << unhandled.size() << "\n";

    std::cout << "\n--- copy: полная копия журнала (архив) ---\n";
    std::vector<Trigger> archive;
    std::ranges::copy(triggers, std::back_inserter(archive));
    std::cout << "  в архиве: " << archive.size() << " записей\n";

    std::cout << "\n--- std::erase_if: убрать обработанные из журнала ---\n";
    std::erase_if(triggers, [](const Trigger& t) { return t.handled; });
    std::cout << "  осталось: " << triggers.size() << "\n";

    std::cout << "\n--- std::find + std::erase: заявка закрыта — удалить из очереди ---\n";
    // find ищет элемент, равный заданному (у std::string есть operator==)
    auto position = std::ranges::find(serviceQueue, std::string{ "Термостат в спальне" });
    if (position != serviceQueue.end())
    {
        std::cout << "  готово: \"" << *position << "\" покидает очередь\n";
        serviceQueue.erase(position); // итератор используется только ДО erase
    }
    // то же одной функцией: std::erase по значению
    std::erase(serviceQueue, "Свет в гостиной");
    std::cout << "  очередь теперь: ";
    printAll(serviceQueue);

    // новая заявка встаёт в КОНЕЦ очереди
    serviceQueue.push_back("Аварийное освещение");
    std::cout << "  новая заявка в конце: ";
    printAll(serviceQueue);

    // list сортируется собственным методом: std::sort требует доступ по номеру
    serviceQueue.sort();
    std::cout << "  после list.sort(): ";
    printAll(serviceQueue);

    std::cout << "\n--- any_of: есть ли срабатывание старше суток ---\n";
    const bool callNeeded = std::ranges::any_of(
        triggers, [](const Trigger& t) { return t.minutesAgo > 24 * 60; });
    std::cout << "  вызывать владельца: " << (callNeeded ? "да" : "нет") << "\n";

    // ============================================================
    // ПРЕДСТАВЛЕНИЯ: filter + transform — лениво, без копий
    // ============================================================
    std::cout << "\n--- std::views::filter | std::views::transform ---\n";
    // имена датчиков с непринятыми срабатываниями старше получаса
    auto staleSensorNames =
        triggers | std::views::filter([](const Trigger& t) { return t.minutesAgo > 30; })
                 | std::views::transform([](const Trigger& t) { return t.sensorName; });
    std::cout << "  тревожные датчики: ";
    for (const auto& name : staleSensorNames) // вычисляется при обходе
    {
        std::cout << name << "; ";
    }
    std::cout << "\n";

    // ============================================================
    // transform + span: смета за электроэнергию
    // ============================================================
    std::cout << "\n--- std::ranges::transform и std::span: смета за свет ---\n";
    // для каждого устройства: тариф стандартного режима * часы работы
    std::vector<Money> bills;
    std::ranges::transform(workHours, std::back_inserter(bills),
                           [](const auto& entry) {
                               return HOURLY_RATE[1] * entry.second; // Money * int
                           });
    std::cout << "  по устройствам: ";
    printAll(bills);
    // одна функция Total принимает и вектор, и массив, и часть вектора
    std::cout << "  итого по всем: " << Total(bills) << "\n";
    std::cout << "  первые два:    " << Total(std::span{ bills }.first(2)) << "\n";
    std::cout << "  час в 3 режимах (std::array): " << Total(HOURLY_RATE) << "\n";

    // ============================================================
    // 3. std::variant + std::visit: команды дому приходят по-разному
    // ============================================================
    std::cout << "\n--- std::variant: команды умному дому ---\n";
    std::vector<Command> commands{
        RemoteCommand{ 3 },
        VoiceCommand{ "включи свет" },
        SensorCommand{ "Датчик движения в прихожей" },
    };
    for (const Command& command : commands)
    {
        // visit вызывает лямбду с тем типом, который сейчас хранится;
        // Overloaded собирает все operator() в один объект
        std::visit(Overloaded{
                       [](const RemoteCommand& remote) {
                           std::cout << "  с пульта, кнопка " << remote.buttonCode << "\n";
                       },
                       [](const VoiceCommand& voice) {
                           std::cout << "  голосом: \"" << voice.phrase << "\"\n";
                       },
                       [](const SensorCommand& sensor) {
                           std::cout << "  по датчику: \"" << sensor.sensorName << "\"\n";
                       },
                   },
                   command);
    }

    // ============================================================
    // 5. ЗАХВАТ ПЕРЕМЕННЫХ: по значению и по ссылке
    // ============================================================
    std::cout << "\n--- Захват по значению и по ссылке ---\n";
    int alertLimit = 60; // порог «тревожного» срабатывания, минут

    // копия порога на момент создания лямбды
    auto byValue = [alertLimit](const Trigger& t) { return t.minutesAgo > alertLimit; };
    // ссылка: лямбда видит текущее значение
    auto byReference = [&alertLimit](const Trigger& t) { return t.minutesAgo > alertLimit; };

    alertLimit = 30; // порог ужесточили ПОСЛЕ создания лямбд

    // byValue сравнивает со старым порогом 60, byReference — с новым 30
    std::cout << "  захват по значению (порог 60): " << std::ranges::count_if(triggers, byValue)
              << " тревожных\n";
    std::cout << "  захват по ссылке   (порог 30): " << std::ranges::count_if(triggers, byReference)
              << " тревожных\n";

    // ============================================================
    // 6. std::function В ПОЛЕ: политика реакции
    // ============================================================
    std::cout << "\n--- std::function в поле: реакция автоматизации ---\n";
    AlertCenter center;
    center.AddTrigger({ "Датчик движения в прихожей", 5, false });
    center.AddTrigger({ "Датчик в кладовке", 120, false });

    // поведение задаётся лямбдой прямо на месте
    center.SetReaction([](const Trigger& t) {
        return "уведомление: " + t.sensorName;
    });
    for (const auto& t : center.Triggers())
    {
        std::cout << "  " << center.React(t) << "\n";
    }

    // поведение можно заменить другой лямбдой — класс не менялся
    center.SetReaction([](const Trigger& t) {
        return t.minutesAgo > 60 ? "СРОЧНО: " + t.sensorName + " — звонок владельцу"
                                 : "в журнал: " + t.sensorName;
    });
    std::cout << "  после смены поведения:\n";
    for (const auto& t : center.Triggers())
    {
        std::cout << "  " << center.React(t) << "\n";
    }

    // захват [this] внутри метода класса: лямбда читает поле порога
    std::cout << "  срабатываний старше порога (" << center.CountStale() << ") — тревога: "
              << (center.NeedsAlert() ? "да" : "нет") << "\n";

    // ============================================================
    // 7. ОБОБЩЁННАЯ ЛЯМБДА: одна printAll для разных контейнеров
    // ============================================================
    std::cout << "\n--- Обобщённая лямбда: печать разных контейнеров ---\n";
    printAll(bills);         // std::vector<Money>
    printAll(serviceQueue);  // std::list<std::string>

    std::cout << "\n========== КОНЕЦ ==========\n";
    return 0;
}
