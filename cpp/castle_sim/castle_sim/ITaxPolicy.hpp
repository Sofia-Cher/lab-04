#pragma once
#include <string>

class ITaxPolicy
{
public:
    virtual ~ITaxPolicy() = default;
    virtual int TaxFor(int income) const = 0;
    virtual std::string GetName() const = 0;
};// LR7 
