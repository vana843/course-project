#include "base_device.hpp"
#include "brightness_policy.hpp"
#include "catalog.hpp"
#include "exceptions.hpp"
#include "house.hpp"
#include "iswitchable.hpp"
#include "lamp.hpp"
#include "money.hpp"
#include "motion_sensor.hpp"
#include "statistics.hpp"
#include "thermostat.hpp"
#include "zone.hpp"

#include <iostream>
#include <memory>
#include <string>
#include <vector>

int main()
{
    using namespace smarthome;

    system("chcp 65001 > nul");

    std::cout << "========== ЛР 6, ЧАСТЬ 1: СТАТИЧЕСКИЙ ПОЛИМОРФИЗМ (C++20) ==========\n";

    // ============================================================
    // П. 1: ПЕРЕГРУЗКА ФУНКЦИЙ — поиск по названию и по инвентарному номеру
    // ============================================================
    std::cout << "\n--- Создание устройств и перегрузка FindDevice ---\n";
    auto livingLamp = std::make_shared<Lamp>("Свет в гостиной",
                                             std::make_unique<StandardBrightnessPolicy>());
    auto hallSensor = std::make_shared<MotionSensor>("Датчик движения в прихожей");
    auto thermostat = std::make_shared<Thermostat>("Термостат в спальне");

    House house("Коттедж на холме");
    house.AddZone("Гостиная");
    Zone& living = house.GetZone(0);

    living.AddDevice(livingLamp);
    living.AddDevice(hallSensor);
    living.AddDevice(thermostat);

    // Обе версии FindDevice: компилятор выбирает по типу аргумента
    std::cout << "Поиск по номеру 1: ";
    if (auto found = living.FindDevice(std::uint64_t{ 1 }); !found.expired())
    {
        std::cout << "найдено \"" << found.lock()->GetName() << "\"\n";
    }
    std::cout << "Поиск по имени: ";
    if (auto found = living.FindDevice(std::string_view{ "Термостат в спальне" }); !found.expired())
    {
        std::cout << "найдено \"" << found.lock()->GetName() << "\"\n";
    }

    // ============================================================
    // П. 2 + 3: КЛАСС MONEY — операторы +, +=, *, <=> и дружественный operator<<
    // ============================================================
    std::cout << "\n--- Money: перегрузка операторов ---\n";
    const Money pricePerLamp{ 2, 50 };  // 2 руб. 50 коп. — цена лампы
    const Money installation{ 5, 0 };   // 5 руб. — монтаж

    Money bill = pricePerLamp * 3 + installation; // 3 лампы + монтаж
    bill += Money{ 0, 99 };                       // доплата 99 коп.
    std::cout << "Смета (цена * 3 + монтаж + 0,99): " << bill << "\n";
    std::cout << std::boolalpha;
    std::cout << "цена < монтажа:  " << (pricePerLamp < installation) << "\n";
    std::cout << "цена == 2,50:    " << (pricePerLamp == Money{ 2, 50 }) << "\n";

    // ============================================================
    // П. 3: operator<< для иерархии — позднее связывание внутри
    // ============================================================
    std::cout << "\n--- operator<< для иерархии: настоящее описание через базу ---\n";
    std::vector<std::shared_ptr<BaseDevice>> devices;
    devices.push_back(livingLamp);
    devices.push_back(hallSensor);
    devices.push_back(thermostat);
    for (const auto& device : devices)
    {
        std::cout << *device << "\n"; // печатает лампу как лампу, датчик как датчик
    }

    // ============================================================
    // П. 4: ШАБЛОННАЯ ФУНКЦИЯ С КОНЦЕПТОМ NUMERIC
    // ============================================================
    std::cout << "\n--- Шаблонная функция Percent ---\n";
    std::cout << "Percent(2, 4)    = " << Percent(2, 4) << " % устройств включено (Percent<int>)\n";
    std::cout << "Percent(1.5, 6.0) = " << Percent(1.5, 6.0)
              << " % счёта оплачено (Percent<double>)\n";
    // Percent(std::string{ "3" }, std::string{ "12" }); // не скомпилируется:
    // error C7602: "Percent": связанные ограничения не соблюдаются (concept Numeric)

    // ============================================================
    // П. 5: ШАБЛОННЫЙ КЛАСС CATALOG (используется с двумя типами)
    // ============================================================
    std::cout << "\n--- Шаблонный класс Catalog ---\n";
    Catalog<Lamp> lampCatalog{ "Каталог ламп" };
    lampCatalog.Add(std::make_unique<Lamp>("Ночник", std::make_unique<EcoBrightnessPolicy>()));
    lampCatalog.Add(std::make_unique<Lamp>("Торшер", std::make_unique<BrightBrightnessPolicy>()));
    std::cout << lampCatalog.GetName() << ": " << lampCatalog.Size()
              << " ламп, из них переключаемых: " << lampCatalog.CountSwitchable() << "\n";
    std::cout << "lampCatalog[0].Describe() -> " << lampCatalog[0].Describe()
              << "  (тип известен точно, без dynamic_cast)\n";

    Catalog<BaseDevice> allDevices{ "Все устройства дома" };
    allDevices.Add(std::make_unique<MotionSensor>("Датчик в кладовке"));
    allDevices.TakeAll(lampCatalog); // U = Lamp: лампы — тоже BaseDevice
    std::cout << "После TakeAll: в общем каталоге " << allDevices.Size() << " устройств, "
              << "в каталоге ламп осталось " << lampCatalog.Size() << "\n";
    std::cout << "Из них переключаемых (ISwitchable): " << allDevices.CountSwitchable() << "\n";

    // Catalog<MotionSensor> тоже компилируется: наследник BaseDevice
    Catalog<MotionSensor> sensorCatalog{ "Каталог датчиков" };
    sensorCatalog.Add(std::make_unique<MotionSensor>("Датчик в кладовке"));
    std::cout << "sensorCatalog: " << sensorCatalog.Size() << " датчик(ов), "
              << "переключаемых: " << sensorCatalog.CountSwitchable() << " (датчики — не ISwitchable)\n";

    // Catalog<std::string> broken; // НЕ СКОМПИЛИРУЕТСЯ:
    // std::derived_from<std::string, BaseDevice> не выполняется

    // ============================================================
    // ЛР 5: исключения сохранены (краткое напоминание)
    // ============================================================
    std::cout << "\n--- Исключения (правила из ЛР 5) ---\n";

    // Лампа ВЫКЛЮЧЕНА -> DeviceOffError
    try
    {
        livingLamp->SetBrightness(150);
    }
    catch (const DeviceOffError& error)
    {
        std::cout << "  [перехвачено DeviceOffError] " << error.what() << "\n";
    }

    // Включаем лампу -> теперь ValueRangeError (150 вне диапазона)
    livingLamp->TurnOn();
    try
    {
        livingLamp->SetBrightness(150);
    }
    catch (const ValueRangeError& error)
    {
        std::cout << "  [перехвачено ValueRangeError] " << error.what() << "\n";
    }

    std::cout << "\n========== КОНЕЦ ==========\n";
    return 0;
}
