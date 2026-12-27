#include <iostream>
#include <sstream>
#include <cstdlib>

#include "Device.h"
#include "Laptop.h"
#include "Desktop.h"

using namespace std;

// Суммарная мощность устройств, у которых источник питания равен source
double GetTotalPower(Device* const* devices, int count, const string& source)
{
    double total = 0;
    for (int i = 0; i < count; i++)
    {
        if (devices[i]->GetPowerSource() == source) // фильтр по источнику питания
        {
            total += devices[i]->GetPowerWatt();
        }
    }
    return total;
}

int main()
{
    system("chcp 65001");

    Laptop laptop("ThinkPad", 4.5, 14);
    Desktop desktop("Aorus", 750, true);

    cout << "Информация (ToString):" << endl;
    cout << "Ноутбук: " << laptop.ToString() << endl;
    cout << "Компьютер: " << desktop.ToString() << endl << endl;
    cout << "Вывод через <<:" << endl;
    cout << laptop << endl;
    cout << desktop << endl << endl;

    stringstream buffer;

    buffer << laptop << endl << desktop << endl;

    Laptop laptopFromStream;
    Desktop desktopFromStream;

    buffer >> laptopFromStream >> desktopFromStream;
    cout << "Прочитано из потока:" << endl;
    cout << laptopFromStream.ToString() << endl;
    cout << desktopFromStream.ToString() << endl << endl;

    Laptop copyLaptop(laptop);

    cout << "Копия ноутбука: " << copyLaptop.ToString() << endl;

    Laptop movedLaptop(move(copyLaptop));

    cout << "Перемещённый ноутбук: " << movedLaptop.ToString() << endl << endl;

    Device* devices[5] = { new Laptop(laptop), new Desktop(desktop), new Laptop("MacBook", 5.2, 13.3),
                           new Desktop("Office", 400, false), new Laptop("Zenbook", 3.8, 14) };

    cout << "Все устройства:" << endl;
    for (int i = 0; i < 5; i++)
    {
        cout << devices[i]->ToString() << endl;
    }

    string sources[2] = { "Аккумулятор", "Сеть" };

    for (int s = 0; s < 2; s++)
    {
        cout << endl << "Устройства с источником питания \"" << sources[s] << "\":" << endl;
        for (int i = 0; i < 5; i++)
        {
            if (devices[i]->GetPowerSource() == sources[s])
            {
                cout << devices[i]->ToString() << endl;
            }
        }
        cout << "Суммарная мощность: " << GetTotalPower(devices, 5, sources[s]) << " Вт" << endl;
    }
    for (int i = 0; i < 5; i++)
    {
        delete devices[i];
    }
    cout << endl << "Введите ноутбук (модель ёмкость диагональ):" << endl;

    Laptop inputLaptop;

    cin >> inputLaptop;
    cout << "Введённый ноутбук: " << inputLaptop << endl;
    cout << endl << "Введите компьютер (модель мощность_БП игровой(1/0)):" << endl;

    Desktop inputDesktop;

    cin >> inputDesktop;
    cout << "Введённый компьютер: " << inputDesktop << endl;
    return 0;
}