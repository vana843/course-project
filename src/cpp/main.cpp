#include "base_device.hpp"
#include "house.hpp"
#include "lamp.hpp"
#include "motion_sensor.hpp"
#include "zone.hpp"

#include <cstdlib>
#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <vector>

#define NOMINMAX // не даём windows.h определять макросы min/max - они ломают ::max()
#include <windows.h>

namespace
{

// Корректный вывод кириллицы в консоли Windows.
// SetConsole*CP не порождает дочерний процесс, поэтому не расходует stdin
// (в отличие от system("chcp 65001")).
void setupConsole()
{
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
}

// Все устройства принадлежат main (уникальные указатели),
// а зоны агрегируют невладеющие указатели на них.
std::vector<std::unique_ptr<smarthome::BaseDevice>> g_devices;

smarthome::BaseDevice* findById(smarthome::BaseDevice::IdType id)
{
    for (auto& device : g_devices)
    {
        if (device->getId() == id)
        {
            return device.get();
        }
    }
    return nullptr;
}

int readInt(const std::string& prompt)
{
    int value = -1;
    std::cout << prompt;
    while (!(std::cin >> value))
    {
        if (std::cin.eof())
        {
            // Ввод закончился (например, при перенаправлении из файла) -
            // завершаем работу корректно, а не зацикливаемся.
            std::cout << "\n[Программа] поток ввода закрыт, завершение работы.\n";
            std::exit(0);
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Неверный ввод. Повторите: ";
    }
    return value;
}

std::string readLine(const std::string& prompt)
{
    std::cout << prompt;
    std::string line;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, line);
    return line;
}

void printHouse(smarthome::House& house)
{
    house.PrintInfo();
}

void addDevice(smarthome::House& house)
{
    std::string zoneName = readLine("Имя зоны: ");
    auto*       zone     = house.FindZone(zoneName);
    if (zone == nullptr)
    {
        std::cout << "Зона \"" << zoneName << "\" не найдена\n";
        return;
    }
    int kind = readInt("Тип устройства (1 - лампа, 2 - датчик движения): ");
    std::string name = readLine("Имя устройства: ");
    if (kind == 1)
    {
        int brightness = readInt("Начальная яркость [0..100]: ");
        g_devices.push_back(std::make_unique<smarthome::Lamp>(name, brightness));
    }
    else
    {
        g_devices.push_back(std::make_unique<smarthome::MotionSensor>(name));
    }
    zone->AddDevice(g_devices.back().get());
}

void controlDevice()
{
    auto* device = findById(static_cast<smarthome::BaseDevice::IdType>(
        readInt("id устройства: ")));
    if (device == nullptr)
    {
        std::cout << "Устройство не найдено\n";
        return;
    }
    int action = readInt("Действие (1 - включить, 2 - выключить, 3 - яркость): ");
    if (action == 1 || action == 2)
    {
        // Полиморфизм недоступен для TurnOn/TurnOff - они только у Lamp,
        // поэтому используем dynamic_cast (RTTI).
        if (auto* lamp = dynamic_cast<smarthome::Lamp*>(device); lamp != nullptr)
        {
            if (action == 1) { lamp->turnOn(); } else { lamp->turnOff(); }
        }
        else
        {
            std::cout << "Это устройство не является лампой\n";
        }
        return;
    }
    auto* lamp = dynamic_cast<smarthome::Lamp*>(device);
    if (lamp == nullptr)
    {
        std::cout << "Яркость есть только у лампы\n";
        return;
    }
    lamp->setBrightness(readInt("Новая яркость [0..100]: "));
}

void simulateMotion(smarthome::House& house)
{
    std::string zoneName = readLine("Имя зоны: ");
    auto*       zone     = house.FindZone(zoneName);
    if (zone == nullptr)
    {
        std::cout << "Зона \"" << zoneName << "\" не найдена\n";
        return;
    }
    int motion = readInt("Движение (1 - есть, 0 - нет): ");
    std::cout << "--- Автоматика зоны \"" << zoneName << "\" ---\n";
    // Автоматика зоны + связка датчик->лампа демонстрируется внутри
    for (std::size_t i = 0; i < zone->GetDeviceCount(); ++i)
    {
        if (auto* sensor = dynamic_cast<smarthome::MotionSensor*>(zone->GetDevice(i));
            sensor != nullptr)
        {
            sensor->detectMotion(motion != 0);
        }
    }
    if (motion != 0)
    {
        zone->ExecuteTurnOnAll();
    }
}

void printDeviceLog()
{
    auto* device = findById(static_cast<smarthome::BaseDevice::IdType>(
        readInt("id устройства: ")));
    if (device != nullptr)
    {
        device->printLog();
    }
    else
    {
        std::cout << "Устройство не найдено\n";
    }
}

// Автодемонстрация тем лаб 3-4 (сохранена как проверочный сценарий)
void autoDemo()
{
    std::cout << "\n=== АВТОДЕМОНСТРАЦИЯ: строки (String/std::string) ===\n\n";
    std::string lampName = "Свет в гостиной";
    std::cout << "Конкатенация: " + std::string{"Лампа: "} + lampName + " (основной канал)\n";
    std::cout << "Найдено с позиции " << lampName.find("гостиной")
              << ", подстрока: \"гостиной\"\n";
    std::cout << "Сравнение: имя "
              << (lampName == "Свет в гостиной" ? "совпало" : "не совпало")
              << " с \"Свет в гостиной\"\n";

    std::cout << "\n=== АВТОДЕМОНСТРАЦИЯ: порядок конструкторов ===\n\n";
    std::cout << "--- Создание устройств (порядок конструкторов) ---\n\n";
    {
        std::unique_ptr<smarthome::BaseDevice> pairedDummy;
        auto livingLamp = std::make_unique<smarthome::Lamp>("Свет в гостиной", 70);
        auto sensor     = std::make_unique<smarthome::MotionSensor>("Датчик движения в прихожей");
        std::cout << "Статика: BaseDevice.nextId() -> " << smarthome::BaseDevice::nextId()
                  << ", всего создано: " << smarthome::BaseDevice::totalCreated() << '\n';

        std::cout << "\n=== АВТОДЕМО: полиморфизм (список BaseDevice) ===\n\n";
        std::vector<smarthome::BaseDevice*> devices;
        devices.push_back(livingLamp.get());
        devices.push_back(sensor.get());
        auto unnamedLamp = std::make_unique<smarthome::Lamp>(); // Безымянная лампа
        devices.push_back(unnamedLamp.get());
        for (const auto* device : devices)
        {
            device->printReport();
        }

        std::cout << "\n=== АВТОДЕМО: правила лампы ===\n\n";
        livingLamp->turnOn();
        livingLamp->turnOff();
        livingLamp->turnOn();

        std::cout << "\n=== АВТОДЕМО: this: передача текущего объекта ===\n\n";
        livingLamp->pairWith(*sensor);

        std::cout << "\n=== АВТОДЕМО: поверхностная и глубокая копия ===\n\n";
        std::unique_ptr<smarthome::BaseDevice> shallow{livingLamp.get() == nullptr ? nullptr : livingLamp->deepCopy()};
        // makeLogOwn у копии поверхностной пары не вызван - журнал общий
        std::unique_ptr<smarthome::BaseDevice> deep{livingLamp->deepCopy()};
        static_cast<smarthome::BaseDevice*>(deep.get())->makeLogOwn();
        std::cout << "Журнал оригинала:\n";
        livingLamp->printLog();
        std::cout << "Журнал глубокого клона:\n";
        deep->printLog();
    }

    std::cout << "\n(Деструкторов в Java нет - в C++ объекты уничтожаются детерминированно)\n";
}

void printMenu()
{
    std::cout << "\n========== УМНЫЙ ДОМ ==========\n"
              << "1 - состояние дома\n"
              << "2 - добавить устройство в зону\n"
              << "3 - управление устройством\n"
              << "4 - симуляция движения (автоматика)\n"
              << "5 - включить всё в зоне\n"
              << "6 - журнал устройства\n"
              << "7 - автодемонстрация (темы лаб 3-4)\n"
              << "0 - выход\n"
              << "Выбор: ";
}

} // namespace

int main()
{
    setupConsole();

    std::cout << "========== КУРСОВОЙ ПРОЕКТ: УМНЫЙ ДОМ (C++) ==========\n\n";

    smarthome::House house("Коттедж на холме");
    house.AddZone("Гостиная");
    house.AddZone("Кухня");
    house.AddZone("Прихожая");

    g_devices.push_back(std::make_unique<smarthome::Lamp>("Основной свет гостиной", 70));
    g_devices.push_back(std::make_unique<smarthome::MotionSensor>("Датчик движения в прихожей"));
    g_devices.push_back(std::make_unique<smarthome::Lamp>("Ночник на кухне", 40));
    g_devices.push_back(std::make_unique<smarthome::Lamp>("Дежурный свет прихожей", 30));

    house.FindZone("Гостиная")->AddDevice(g_devices[0].get());
    house.FindZone("Прихожая")->AddDevice(g_devices[1].get());
    house.FindZone("Кухня")->AddDevice(g_devices[2].get());
    house.FindZone("Прихожая")->AddDevice(g_devices[3].get());

    // Сценарий "умного дома": датчик движения знает свою лампу
    // (хранит указатель на неё) и включает её при обнаружении движения.
    if (auto* sensor = dynamic_cast<smarthome::MotionSensor*>(g_devices[1].get()))
    {
        if (auto* lamp = dynamic_cast<smarthome::Lamp*>(g_devices[3].get()))
        {
            sensor->acceptLamp(*lamp);
        }
    }

    bool running = true;
    while (running)
    {
        printMenu();
        int choice = readInt("");
        switch (choice)
        {
            case 1: printHouse(house); break;
            case 2: addDevice(house); break;
            case 3: controlDevice(); break;
            case 4: simulateMotion(house); break;
            case 5: {
                std::string zoneName = readLine("Имя зоны: ");
                if (auto* zone = house.FindZone(zoneName); zone != nullptr)
                {
                    zone->ExecuteTurnOnAll();
                }
                else
                {
                    std::cout << "Зона \"" << zoneName << "\" не найдена\n";
                }
                break;
            }
            case 6: printDeviceLog(); break;
            case 7: autoDemo(); break;
            case 0: running = false; break;
            default: std::cout << "Нет такого пункта\n"; break;
        }
    }

    std::cout << "\n========== КОНЕЦ РАБОТЫ ==========\n";
    return 0;
}
