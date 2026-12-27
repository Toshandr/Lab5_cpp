#include "Desktop.h"



#include <sstream>



Desktop::Desktop(std::string model, int psuWatt, bool isGaming) : Device(model)
{
    this->psuWatt = new int(psuWatt);
    this->isGaming = new bool(isGaming);
}

Desktop::Desktop() 
{
    psuWatt = new int(0);
    isGaming = new bool(false);
}

Desktop::Desktop(const Desktop& other) : Device(other) // конструктор копирования
{
    psuWatt = new int(*other.psuWatt);
    isGaming = new bool(*other.isGaming);
}

Desktop::Desktop(Desktop&& other) noexcept : Device(std::move(other)) // конструктор перемещения
{
    psuWatt = other.psuWatt;
    isGaming = other.isGaming;
    other.psuWatt = nullptr;
    other.isGaming = nullptr;
}

Desktop& Desktop::operator=(const Desktop& other) // оператор копирующего присваивания
{
    if (this != &other)
    {
        Device::operator=(other);// присваиваем часть Device
        *psuWatt = *other.psuWatt;
        *isGaming = *other.isGaming;
    }
    return *this;
}

Desktop& Desktop::operator=(Desktop&& other) noexcept // оператор перемещающего присваивания
{
    if (this != &other)
    {
        Device::operator=(std::move(other));// перемещаем часть Device
        delete psuWatt;// удаляем старые значения
        delete isGaming;
        psuWatt = other.psuWatt;// забираем значения у other
        isGaming = other.isGaming;
        other.psuWatt = nullptr;// у other обнуляем
        other.isGaming = nullptr;
    }
    return *this;
}

Desktop::~Desktop() 
{
    delete psuWatt;
    delete isGaming;
}

void Desktop::change(std::string model, int psuWatt, bool isGaming) // изменение полей
{
    Device::change(model);// меняем часть Device
    *this->psuWatt = psuWatt;
    *this->isGaming = isGaming;
}

int Desktop::getPsuWatt() const 
{
    return *psuWatt;
}

bool Desktop::getIsGaming() const 
{
    return *isGaming;
}

double Desktop::GetPowerWatt() const 
{
    return *psuWatt;
}

std::string Desktop::GetPowerSource() const 
{
    return "Сеть";
}

std::string Desktop::ToString() const 
{
    std::ostringstream stream;// поток нужен, чтобы собрать строку из чисел и текста
    stream << Device::ToString() << ", блок питания: " << *psuWatt << " Вт, игровой: " << (*isGaming ? "да" : "нет")<< ", мощность: " << GetPowerWatt() << " Вт, источник питания: " << GetPowerSource();
    return stream.str();
}

std::ostream& operator<<(std::ostream& out, const Desktop& desktop) 
{
    out << static_cast<const Device&>(desktop) << " " << *desktop.psuWatt << " " << *desktop.isGaming;
    return out;
}

std::istream& operator>>(std::istream& in, Desktop& desktop) 
{
    in >> static_cast<Device&>(desktop);
    in >> *desktop.psuWatt >> *desktop.isGaming;
    return in;
}