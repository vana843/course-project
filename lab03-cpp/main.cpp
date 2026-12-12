#include "house.hpp"
#include "lamp.hpp"
#include "zone.hpp"

#include <iostream>
#include <memory>
#include <optional>
#include <utility>
#include <vector>

int main()
{
    using namespace smarthome;

    // Чтобы в консоли Windows корректно отображалась кириллица
    system("chcp 65001 > nul");

    std::cout << "========== ЛР 3, ЧАСТЬ 2: УМНЫЕ УКАЗАТЕЛИ ==========\n\n";

    // ============================================================
    // Независимые лампы (объекты агрегации): создаются через
    // std::make_shared — несколько владельцев, ни одного new/delete
    // ============================================================
    std::cout << "--- Создание независимых ламп (std::make_shared) ---\n";
    auto livingLamp  = std::make_shared<Lamp>(101, "Основной свет гостиной", 70);
    auto kitchenLamp = std::make_shared<Lamp>(102, "Потолочный свет кухни", 40);
    auto hallLamp    = std::make_shared<Lamp>(103, "Свет в прихожей", 30);
    auto balconyLamp = std::make_shared<Lamp>(104, "Лампа на балконе", 60);
    auto staticLamp  = std::make_shared<Lamp>(201, "Аварийный свет", 100);

    std::cout << "\n--- Начальное состояние ламп ---\n";
    livingLamp->PrintState();
    kitchenLamp->PrintState();
    hallLamp->PrintState();
    balconyLamp->PrintState();
    staticLamp->PrintState();

    // ============================================================
    // Проверка правил лампы (как в ЛР 2)
    // ============================================================
    std::cout << "\n--- Проверка правил: яркость и включение/выключение ---\n";
    livingLamp->TurnOn();
    livingLamp->SetBrightness(85);  // OK
    livingLamp->SetBrightness(150); // яркость вне диапазона -> отказ
    livingLamp->TurnOff();
    livingLamp->SetBrightness(20);  // лампа выключена -> отказ
    livingLamp->TurnOn();           // восстанавливается яркость 85

    // ============================================================
    // unique_ptr: динамические объекты БЕЗ new/delete
    // (замена dynLamp = new Lamp и dynArray = new Lamp*[N] из ЛР 2)
    // ============================================================
    std::cout << "\n--- std::unique_ptr: временные лампы и передача владения ---\n";
    std::shared_ptr<Lamp> deskLamp; // станет владельцем настольной лампы позже
    {
        // Временная лампа — единственный владелец unique_ptr.
        // Уничтожится САМА на закрывающей скобке блока, без delete.
        auto tempLamp = std::make_unique<Lamp>(401, "Временная диагностическая", 45);
        tempLamp->PrintState();

        // Передача владения: скопировать unique_ptr нельзя, только std::move
        auto uniqueDesk = std::make_unique<Lamp>(301, "Настольная лампа", 55);
        auto movedDesk  = std::move(uniqueDesk);
        std::cout << "[unique_ptr] Владение передано через std::move: исходный указатель "
                  << (uniqueDesk ? "НЕ пуст" : "пуст (uniqueDesk == nullptr)") << "\n";

        // «Массив динамических ламп» из ЛР 2 -> vector<unique_ptr>
        std::vector<std::unique_ptr<Lamp>> dynLamps;
        dynLamps.push_back(std::make_unique<Lamp>(302, "Динамическая лампа А", 25));
        dynLamps.push_back(std::make_unique<Lamp>(303, "Динамическая лампа Б", 75));
        for (const auto& lamp : dynLamps)
        {
            lamp->PrintState();
        }

        // Настольная лампа переходит к нескольким владельцам:
        // unique_ptr -> shared_ptr (тоже через std::move, без копий)
        deskLamp = std::shared_ptr<Lamp>(std::move(movedDesk));
        std::cout << "[shared_ptr] Настольная лампа перешла под управление shared_ptr, use_count="
                  << deskLamp.use_count() << " (вторым владельцем станет зона)\n";
    }
    // Здесь tempLamp и обе лампы из dynLamps уничтожены автоматически:
    std::cout << "[unique_ptr] Вышли из блока: временная лампа и массив уничтожены БЕЗ delete\n";

    // ============================================================
    // Композиция (дом владеет зонами) + агрегация (зоны + лампы)
    // ============================================================
    std::cout << "\n--- Дом: композиция + агрегация через умные указатели ---\n";

    // Наблюдатель weak_ptr — создаётся заранее, живёт дольше дома
    std::weak_ptr<Lamp> hallWatcher;

    {
        // Вложенный блок: дом и его зоны уничтожатся на выходе из блока
        House myHouse("Коттедж на холме");

        myHouse.AddZone("Гостиная");
        myHouse.AddZone("Кухня");
        myHouse.AddZone("Прихожая");

        // FindZone теперь возвращает std::optional<std::size_t> вместо Zone*
        auto livingIdx  = myHouse.FindZone("Гостиная");
        auto kitchenIdx = myHouse.FindZone("Кухня");
        auto hallIdx    = myHouse.FindZone("Прихожая");

        if (livingIdx && kitchenIdx && hallIdx)
        {
            Zone& living  = myHouse.GetZone(*livingIdx);  // невладеющая ссылка
            Zone& kitchen = myHouse.GetZone(*kitchenIdx);
            Zone& hall    = myHouse.GetZone(*hallIdx);

            // Агрегация: передаём копии shared_ptr — владельцев становится больше
            living.AddLamp(livingLamp);
            std::cout << "[shared_ptr] use_count лампы \"Основной свет гостиной\": "
                      << livingLamp.use_count() << " (main + зона)\n";
            living.AddLamp(deskLamp);
            living.AddLamp(staticLamp);

            kitchen.AddLamp(kitchenLamp);

            hall.AddLamp(hallLamp);
            hall.AddLamp(balconyLamp);

            // Лампа, живущая ТОЛЬКО в зоне: единственный владелец — зона
            auto pantryLamp = std::make_shared<Lamp>(105, "Свет в кладовке", 20);
            hallWatcher     = pantryLamp; // weak_ptr не увеличивает use_count
            hall.AddLamp(std::move(pantryLamp));
            std::cout << "[weak_ptr] Наблюдатель за \"Свет в кладовке\" создан, use_count="
                      << hallWatcher.use_count() << " (weak_ptr владение не создаёт)\n";

            // Проверка правила: ёмкость зоны
            std::cout << "\n--- Проверка правила: ёмкость зоны ---\n";
            hall.AddLamp(kitchenLamp); // 3-я — OK
            hall.AddLamp(livingLamp);  // 4-я — OK (MAX=4)
            hall.AddLamp(deskLamp);    // 5-я — должна быть отклонена

            std::cout << "\n--- Состояние дома (доступ через объект-целое) ---\n";
            myHouse.PrintInfo();

            // weak_ptr в деле: FindLamp возвращает weak_ptr, для доступа нужен lock()
            std::cout << "\n--- weak_ptr: доступ к лампе через lock() ---\n";
            if (auto found = living.FindLamp(101).lock())
            {
                found->SetBrightness(40);
            }

            // Невладеющая ссылка (в ЛР 2 был Lamp& refLamp)
            Lamp& refLamp = *kitchenLamp;
            refLamp.TurnOn();
            refLamp.SetBrightness(90);

            // Автоматика: активная зона
            std::cout << "\n--- Автоматика при АКТИВНОЙ зоне ---\n";
            living.ExecuteTurnOnAll();

            // Автоматика: отключённая зона
            std::cout << "\n--- Отключение зоны и попытка автоматики ---\n";
            living.SetActive(false);
            living.ExecuteTurnOnAll(); // должна быть отклонена

            // weak_ptr: пока объект жив, lock() работает
            std::cout << "\n--- weak_ptr: объект ещё жив ---\n";
            if (auto lamp = hallWatcher.lock())
            {
                lamp->PrintState();
                std::cout << "[weak_ptr] lock() вернул доступ к живому объекту\n";
            }
        }

        std::cout << "\n--- Выход из вложенного блока: дом и зоны уничтожаются ---\n";
        std::cout << "(Композиция: зоны умирают вместе с домом. Лампа из кладовки теряет\n";
        std::cout << "последнего владельца и умирает тоже. Остальные лампы живы: у них есть\n";
        std::cout << "владельцы в main — агрегация сохранена.)\n";
    } // деструктор дома -> деструкторы зон -> свет в кладовке (последний владелец исчез)

    // ============================================================
    // weak_ptr после смерти объекта
    // ============================================================
    std::cout << "\n--- weak_ptr: объект уничтожен ---\n";
    if (auto lamp = hallWatcher.lock())
    {
        lamp->PrintState();
    }
    else
    {
        std::cout << "[weak_ptr] lock() вернул ПУСТОЙ указатель: \"Свет в кладовке\" уничтожен\n";
        std::cout << "[weak_ptr] вместе с зоной (последний владелец). Программа обработала\n";
        std::cout << "[weak_ptr] это корректно — висячего указателя нет.\n";
    }

    // ============================================================
    // После уничтожения дома: лампы живы (агрегация, как в ЛР 2)
    // ============================================================
    std::cout << "\n--- После уничтожения дома ---\n";
    std::cout << "Лампы всё ещё живы (у них остался владелец main):\n";
    livingLamp->PrintState();
    kitchenLamp->PrintState();
    hallLamp->PrintState();
    balconyLamp->PrintState();
    deskLamp->PrintState();

    // Счётчик владельцев уменьшился: зоны отпустили лампы
    std::cout << "[shared_ptr] use_count лампы \"Основной свет гостиной\": "
              << livingLamp.use_count() << " (остался только main)\n";

    // ============================================================
    // Освобождение: уменьшаем число владельцев, delete не нужен
    // ============================================================
    std::cout << "\n--- Освобождение ламп без delete ---\n";
    deskLamp->TurnOff();
    std::cout << "[shared_ptr] deskLamp.reset(): у Настольной лампы не осталось владельцев:\n";
    deskLamp.reset(); // здесь умрёт лампа — деструктор напечатает сообщение
    std::cout << "[shared_ptr] Объект уничтожен автоматически при reset(), ни одного delete\n";

    std::cout << "\n========== КОНЕЦ ДЕМОНСТРАЦИИ ==========\n";
    std::cout << "(Оставшиеся лампы умрут при выходе из main вместе с последними владельцами:\n";
    std::cout << " каждый shared_ptr отпустит владение, последний — уничтожит объект.)\n";

    return 0;
}
