#include "Device.h"



Device::Device() // конструктор без параметров
{
    model = new std::string("");
}

Device::Device(std::string model) // конструктор с параметрами
{
    this->model = new std::string(model);
}

Device::Device(const Device& other) // конструктор копирования
{
    model = new std::string(*other.model);
}

Device::Device(Device&& other) noexcept // конструктор перемещения
{
    model = other.model;// забираем указатель у other
    other.model = nullptr;// у other обнуляем
}

Device& Device::operator=(const Device& other) // оператор копирующего присваивания
{
    if (this != &other)
    {
        *model = *other.model;
    }
    return *this;
}

Device& Device::operator=(Device&& other) noexcept // оператор перемещающего присваивания
{
    if (this != &other)
    {
        delete model;// удаляем старое значение (delete nullptr безопасен)
        model = other.model;// забираем значение у other
        other.model = nullptr;// у other обнуляем
    }
    return *this;
}

Device::~Device() // деструктор
{
    delete model;
}

void Device::change(std::string model) // изменение полей
{
    *this->model = model;
}

std::string Device::getModel() const 
{
    return *model;
}

std::string Device::ToString() const 
{
    return "модель: " + *model;
}

std::ostream& operator<<(std::ostream& out, const Device& device) {
    out << *device.model;
    return out;
}

std::istream& operator>>(std::istream& in, Device& device) 
{
    in >> *device.model;
    return in;
}