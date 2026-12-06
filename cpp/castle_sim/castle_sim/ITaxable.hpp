#pragma once
#include <string>

class ITaxable
{
public:
    virtual ~ITaxable() = default;
    virtual int CalculateTax() const = 0;
    virtual std::string GetTaxpayerName() const = 0;
};// LR7 
