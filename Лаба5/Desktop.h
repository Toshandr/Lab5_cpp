#pragma once

#include "Device.h"

class Desktop : public Device
{
    int* psuWatt;// мощность
    bool* isGaming;
public:
    Desktop(); 
    Desktop(std::string model, int psuWatt, bool isGaming); 
    Desktop(const Desktop& other); 
    Desktop(Desktop&& other) noexcept; 

    Desktop& operator=(const Desktop& other); 
    Desktop& operator=(Desktop&& other) noexcept; 

    ~Desktop() override; 

    void change(std::string model, int psuWatt, bool isGaming);
    int getPsuWatt() const; 
    bool getIsGaming() const;
    double GetPowerWatt() const override; 
    std::string GetPowerSource() const override;

    std::string ToString() const override; 
    friend std::ostream& operator<<(std::ostream& out, const Desktop& desktop); 
    friend std::istream& operator>>(std::istream& in, Desktop& desktop);
};