#pragma once

#include "Device.h"

class Laptop : public Device
{
    double* batteryAh;
    double* screenSize;
public:
    Laptop();
    Laptop(std::string model, double batteryAh, double screenSize); 
    Laptop(const Laptop& other);
    Laptop(Laptop&& other) noexcept;

    Laptop& operator=(const Laptop& other); 
    Laptop& operator=(Laptop&& other) noexcept; 

    ~Laptop() override; 

    void change(std::string model, double batteryAh, double screenSize); 
    double getBatteryAh() const; 
    double getScreenSize() const; 
    double GetPowerWatt() const override; 
    std::string GetPowerSource() const override;

    std::string ToString() const override; 
    friend std::ostream& operator<<(std::ostream& out, const Laptop& laptop); 
    friend std::istream& operator>>(std::istream& in, Laptop& laptop); 
};