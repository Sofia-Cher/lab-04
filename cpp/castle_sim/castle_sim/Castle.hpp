#pragma once
#include "Barracks.hpp"
#include "ITaxable.hpp"
#include "Gold.hpp"
#include <string>

class Castle {
private:
    std::string m_name;
    Gold m_gold;
    Barracks m_barracks;

public:
    Castle(const std::string& name, long long gold, const std::string& barracksName, int barracksCapacity);
    ~Castle() noexcept;

    void SpendGold(int amount);
    void SpendGold(const Gold& amount);

    void CollectTaxes(const Gold& amount);
    void CollectTaxFrom(const ITaxable& payer);
    Barracks& GetBarracks();
    void PrintStatus() const;

    friend std::ostream& operator<<(std::ostream& out, const Castle& castle);
};// LR7 
