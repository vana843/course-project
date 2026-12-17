#include "base_device.hpp"
#include "brightness_policy.hpp"
#include "exceptions.hpp"
#include "house.hpp"
#include "iswitchable.hpp"
#include "lamp.hpp"
#include "motion_sensor.hpp"
#include "thermostat.hpp"
#include "zone.hpp"

#include <iostream>
#include <memory>
#include <string>
#include <vector>

using namespace smarthome;

namespace
{

// П. 4: РАННЕЕ и ПОЗДНЕЕ связывание через указатель на базовый класс
void DemoBinding(BaseDevice& device)
{
    std::cout << "\n--- Раннее и позднее связывание ---\n";
    std::cout << "device.Kind()      -> " << device.Kind()
              << "   (РАННЕЕ: невиртуальный, по типу указателя BaseDevice*)\n";
    std::cout << "device.Describe()  -> " << device.Describe()
              << "\n   (ПОЗДНЕЕ: виртуальный, по настоящему типу объекта)\n";
}

// П. 5: dynamic_cast — команда только тому, кто реализует ISwitchable
void TrySwitchOn(BaseDevice& device)
{
    std::cout << "\n--- dynamic_cast: включает ли устройство? ---\n";
    if (auto* switchable = dynamic_cast<ISwitchable*>(&device))
    {
        switchable->TurnOn();
        std::cout << "(объект реализует ISwitchable — команда принята)\n";
    }
    else
    {
        std::cout << device.GetName() << ": это не ISwitchable — на управление не реагирует\n";
    }
}

// П. 7: обработчики идут от частного типа к общему, перехват по const&
void TryBrightness(Lamp& lamp, int value)
{
    try
    {
        lamp.SetBrightness(value);
        std::cout << "  -> действие выполнено успешно\n";
    }
    catch (const ValueRangeError& error) // частный (logic_error) — первым
    {
        std::cout << "  [перехвачено ValueRangeError] " << error.what() << "\n";
    }
    catch (const DeviceOffError& error)  // другой частный (runtime_error)
    {
        std::cout << "  [перехвачено DeviceOffError] " << error.what() << "\n";
    }
    catch (const std::exception& error)  // общий — последним
    {
        std::cout << "  [перехвачено std::exception] " << error.what() << "\n";
    }
}

} // namespace

int main()
{
    using namespace smarthome;

    system("chcp 65001 > nul");

    std::cout << "========== ЛР 5, ЧАСТЬ 1: ПОЛИМОРФИЗМ (C++) ==========\n";

    // П. 6: статическое конфигурирование — политика задаётся при создании
    std::cout << "\n--- Создание устройств ---\n";
    auto livingLamp = std::make_shared<Lamp>("Свет в гостиной",
                                             std::make_unique<StandardBrightnessPolicy>());
    auto hallSensor = std::make_shared<MotionSensor>("Датчик движения в прихожей");
    auto thermostat = std::make_shared<Thermostat>("Термостат в спальне");

    // П. 4: раннее и позднее связывание через ссылку на BaseDevice
    DemoBinding(*livingLamp);

    // П. 5: dynamic_cast — датчик команду не принимает, лампы и термостат — принимают
    TrySwitchOn(*livingLamp);
    TrySwitchOn(*thermostat);
    TrySwitchOn(*hallSensor);

    // П. 6: динамическое конфигурирование — подмена объекта поведения во время работы
    std::cout << "\n--- Конфигурирование: статическое и динамическое ---\n";
    livingLamp->TurnOn(); // режим задан при создании: Стандартный, 60%
    std::cout << "Подменяем объект поведения: Standard -> Eco (уже во время работы)\n";
    livingLamp->SetPolicy(std::make_unique<EcoBrightnessPolicy>());
    livingLamp->TurnOff();
    livingLamp->TurnOn(); // теперь яркость 30% — поведение изменилось

    // Дом (ЛР 2–4): композиция и агрегация
    std::cout << "\n--- Дом: композиция и агрегация ---\n";
    House house("Коттедж на холме");
    house.AddZone("Гостиная");
    house.AddZone("Спальня");
    Zone& living = house.GetZone(*house.FindZone("Гостиная"));
    Zone& bedroom = house.GetZone(*house.FindZone("Спальня"));

    living.AddDevice(livingLamp);
    living.AddDevice(std::dynamic_pointer_cast<BaseDevice>(thermostat));

    // П. 7: правила стали исключениями — перехват по const&, от частного к общему
    std::cout << "\n--- Исключения: ёмкость зоны (5-е устройство) ---\n";
    auto corridorLamp = std::make_shared<Lamp>("Свет в коридоре",
                                               std::make_unique<StandardBrightnessPolicy>());
    try
    {
        living.AddDevice(corridorLamp); // 4-е — успешно
        living.AddDevice(corridorLamp); // дубль -> DuplicateDeviceError
    }
    catch (const DuplicateDeviceError& error) // частный
    {
        std::cout << "  [перехвачено DuplicateDeviceError] " << error.what() << "\n";
    }
    catch (const std::exception& error) // общий — последним
    {
        std::cout << "  [перехвачено std::exception] " << error.what() << "\n";
    }

    std::cout << "\n--- Исключение: ёмкость зоны (5-е устройство) ---\n";
    auto deskLamp = std::make_shared<Lamp>("Настольная лампа",
                                           std::make_unique<StandardBrightnessPolicy>());
    try
    {
        living.AddDevice(deskLamp); // 4-е — успешно
        living.AddDevice(hallSensor); // 5-е -> ZoneCapacityError
    }
    catch (const ZoneCapacityError& error)
    {
        std::cout << "  [перехвачено ZoneCapacityError] " << error.what() << "\n";
    }

    std::cout << "\n--- Исключение: дубликат устройства ---\n";
    try
    {
        bedroom.AddDevice(corridorLamp); // лампу добавили
        bedroom.AddDevice(corridorLamp); // тот же объект ещё раз -> дубликат
    }
    catch (const DuplicateDeviceError& error)
    {
        std::cout << "  [перехвачено DuplicateDeviceError] " << error.what() << "\n";
    }

    house.PrintInfo();

    // П. 7: неактивная зона -> исключение
    std::cout << "\n--- Исключение: автоматика в отключённой зоне ---\n";
    living.SetActive(false);
    try
    {
        living.ExecuteTurnOnAll();
    }
    catch (const ZoneInactiveError& error)
    {
        std::cout << "  [перехвачено ZoneInactiveError] " << error.what() << "\n";
    }

    // П. 7: правила лампы — исключения, перехват от частного к общему
    std::cout << "\n--- Исключения лампы: 150 (диапазон), 20 (выключена) ---\n";
    living.SetActive(true);
    TryBrightness(*livingLamp, 85);  // успешно
    TryBrightness(*livingLamp, 150); // ValueRangeError
    livingLamp->TurnOff();
    TryBrightness(*livingLamp, 20);  // DeviceOffError

    std::cout << "\n========== КОНЕЦ ==========\n";
    return 0;
}
