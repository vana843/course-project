#include "base_device.hpp"
#include "device_log.hpp"
#include "lamp.hpp"
#include "motion_sensor.hpp"

#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace
{

// П. 9: строки — конкатенация, поиск (find), подстрока (substr), сравнение
void DemoStrings()
{
    std::cout << "\n--- Строки (std::string) ---\n";

    std::string name = "Свет в гостиной";
    std::string detail = "(основной канал)";

    const std::string label = "Лампа: " + name; // конкатенация
    std::string full = label + " " + detail;    // и дописывание
    std::cout << "Конкатенация: " << full << "\n";

    const auto pos = name.find("гостиной"); // поиск подстроки
    if (pos != std::string::npos)
    {
        const std::string room = name.substr(pos); // подстрока до конца
        std::cout << "Найдено с позиции " << pos << ", подстрока: \"" << room << "\"\n";
    }

    if (name == "Свет в гостиной") // сравнение содержимого
    {
        std::cout << "Сравнение: имя совпало с \"Свет в гостиной\"\n";
    }
}

} // namespace

int main()
{
    using namespace smarthome;

    system("chcp 65001 > nul"); // кириллица в консоли Windows

    std::cout << "========== ЛР 4, ЧАСТЬ 1: НАСЛЕДОВАНИЕ (C++) ==========\n";

    DemoStrings();

    // П. 5 + 11: порядок конструкторов (сначала база, затем наследник)
    // и статический генератор инвентарных номеров
    std::cout << "\n--- Создание устройств (порядок конструкторов) ---\n";
    auto livingLamp = std::make_unique<Lamp>("Свет в гостиной", 70);
    auto hallSensor = std::make_unique<MotionSensor>("Датчик движения в прихожей");

    std::cout << "Статика: BaseDevice::NextId() -> " << BaseDevice::NextId()
              << ", всего создано: " << BaseDevice::TotalCreated() << "\n";

    // П. 12: массив unique_ptr<BaseDevice> из разных наследников,
    // работа через указатель на базовый класс
    std::cout << "\n--- Полиморфизм: вектор unique_ptr<BaseDevice> ---\n";
    std::vector<std::unique_ptr<BaseDevice>> devices;
    devices.push_back(std::move(livingLamp));
    devices.push_back(std::move(hallSensor));
    devices.push_back(std::make_unique<Lamp>()); // конструктор по умолчанию

    for (const auto& device : devices)
    {
        device->PrintReport(); // унаследованный вызов: Describe() + GetStateLine()
    }

    // Правила лампы (сохранены из ЛР 2)
    std::cout << "\n--- Правила лампы ---\n";
    auto& lamp = dynamic_cast<Lamp&>(*devices.front());
    lamp.TurnOn();
    lamp.SetBrightness(85);  // OK
    lamp.SetBrightness(150); // вне диапазона -> отказ
    lamp.TurnOff();
    lamp.SetBrightness(20);  // выключена -> отказ

    // П. 10: this — передача текущего объекта другому объекту
    std::cout << "\n--- this: передача текущего объекта ---\n";
    auto& sensor = dynamic_cast<MotionSensor&>(*devices[1]);
    lamp.PairWith(sensor); // внутри: sensor.AcceptLamp(*this)

    // П. 7: поверхностная копия — журнал общий с оригиналом
    std::cout << "\n--- Поверхностная копия (копирование по умолчанию) ---\n";
    devices.front()->AddLogLine("включена вручную");
    Lamp lampCopy = dynamic_cast<Lamp&>(*devices.front()); // конструктор копирования
    lampCopy.AddLogLine("запись через КОПИЮ");
    std::cout << "Журнал оригинала (запись копии видна и здесь):\n";
    devices.front()->PrintLog();

    // П. 7: глубокая копия — Clone() делает копии собственный журнал
    std::cout << "\n--- Глубокая копия (Clone) ---\n";
    auto lampClone = devices.front()->Clone();
    lampClone->AddLogLine("запись через КЛОН");
    std::cout << "Журнал оригинала (запись клона НЕ видна):\n";
    devices.front()->PrintLog();
    std::cout << "Журнал клона:\n";
    lampClone->PrintLog();

    // П. 10: проверка самоприсваивания в операторе присваивания
    std::cout << "\n--- this: самоприсваивание ---\n";
    Lamp& lampRef = dynamic_cast<Lamp&>(*devices.front());
    lampRef = lampRef; // this == &other -> оператор отклоняет присваивание

    // П. 6: виртуальный деструктор — уничтожение наследника через базу
    std::cout << "\n--- Виртуальный деструктор ---\n";
    {
        std::unique_ptr<BaseDevice> device = std::make_unique<MotionSensor>("Временный датчик");
        std::cout << "device.reset() через unique_ptr<BaseDevice>:\n";
        device.reset(); // сначала ~MotionSensor, затем ~BaseDevice
        std::cout << "(без virtual деструктор MotionSensor не вызвался бы — "
                     "неопределённое поведение)\n";
    }

    // П. 5: порядок конструкторов/деструкторов на стеке
    std::cout << "\n--- Порядок: конструктор базы -> наследника; деструкторы наоборот ---\n";
    {
        Lamp stackLamp{"Ночник на кухне", 10};
        std::cout << "(выход из блока)\n";
    }

    std::cout << "\n--- Конец: вектор уничтожается, деструкторы в обратном порядке ---\n";
    devices.clear();

    std::cout << "\n========== КОНЕЦ ДЕМОНСТРАЦИИ ==========\n";
    return 0;
}
