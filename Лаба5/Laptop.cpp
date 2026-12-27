#include "Laptop.h"

#include <sstream>



Laptop::Laptop(std::string model, double batteryAh, double screenSize) : Device(model) 
{
    this->batteryAh = new double(batteryAh);
    this->screenSize = new double(screenSize);
}

Laptop::Laptop()
{
    batteryAh = new double(0);
    screenSize = new double(0);
}

Laptop::Laptop(const Laptop& other) : Device(other) // конструктор копирования
{
    batteryAh = new double(*other.batteryAh);
    screenSize = new double(*other.screenSize);
}

Laptop::Laptop(Laptop&& other) noexcept : Device(std::move(other)) // конструктор перемещения
{
    batteryAh = other.batteryAh;
    screenSize = other.screenSize;
    other.batteryAh = nullptr;
    other.screenSize = nullptr;
}

Laptop& Laptop::operator=(const Laptop& other) // оператор копирующего присваивания
{
    if (this != &other)
    {
        Device::operator=(other);// присваиваем часть Device
        *batteryAh = *other.batteryAh;
        *screenSize = *other.screenSize;
    }
    return *this;
}

Laptop& Laptop::operator=(Laptop&& other) noexcept // оператор перемещающего присваивания
{
    if (this != &other)
    {
        Device::operator=(std::move(other));// перемещаем часть Device
        delete batteryAh;// удаляем старые значения
        delete screenSize;
        batteryAh = other.batteryAh;// забираем значения у other
        screenSize = other.screenSize;
        other.batteryAh = nullptr;// у other обнуляем
        other.screenSize = nullptr;
    }
    return *this;
}

Laptop::~Laptop() 
{
    delete batteryAh;
    delete screenSize;
}

void Laptop::change(std::string model, double batteryAh, double screenSize) 
{
    Device::change(model);// меняем часть Device
    *this->batteryAh = batteryAh;
    *this->screenSize = screenSize;
}

double Laptop::getBatteryAh() const 
{
    return *batteryAh;
}

double Laptop::getScreenSize() const 
{
    return *screenSize;
}

double Laptop::GetPowerWatt() const // мощность
{
    return *batteryAh * 11.1;
}

std::string Laptop::GetPowerSource() const 
{
    return "Аккумулятор";
}

std::string Laptop::ToString() const 
{
    std::ostringstream stream;
    stream << Device::ToString() << ", ёмкость аккумулятора: " << *batteryAh << " А·ч, диагональ: " << *screenSize << " дюймов, мощность: " << GetPowerWatt() << " Вт, источник питания: " << GetPowerSource();
    return stream.str();
}

std::ostream& operator<<(std::ostream& out, const Laptop& laptop) 
{
    out << static_cast<const Device&>(laptop) << " " << *laptop.batteryAh << " " << *laptop.screenSize;
    return out;
}
std::istream& operator>>(std::istream& in, Laptop& laptop) 
{
    in >> static_cast<Device&>(laptop);
    in >> *laptop.batteryAh >> *laptop.screenSize;
    return in;
}