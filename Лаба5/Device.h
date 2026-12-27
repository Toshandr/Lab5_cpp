#pragma once

#include <iostream>
#include <string>
#include <utility>

class Device
{
    std::string* model;
public:
    Device(); 
    Device(std::string model);
    Device(const Device& other); 
    Device(Device&& other) noexcept; 
    Device& operator=(const Device& other);
    Device& operator=(Device&& other) noexcept; 

    virtual ~Device();

    void change(std::string model);
    std::string getModel() const; 
    virtual double GetPowerWatt() const = 0; 
    virtual std::string GetPowerSource() const = 0; 

    virtual std::string ToString() const;
    friend std::ostream& operator<<(std::ostream& out, const Device& device); 
    friend std::istream& operator>>(std::istream& in, Device& device); 
};