#include "Castle.hpp"
#include "Exceptions.hpp"
#include <iostream>
#include <stdexcept>

Castle::Castle(const std::string& name, long long gold, const std::string& barracksName, int barracksCapacity)
    : m_name(name), m_gold(Gold{ gold }), m_barracks(barracksName, barracksCapacity)
{
    std::cout << "[Castle] Основан замок: " << m_name << " (золото: " << gold << ")\n";
}

Castle::~Castle() noexcept {
    std::cout << "[Castle] Замок " << m_name << " пал...\n";
}

void Castle::SpendGold(int amount) {
    if (amount < 0) throw std::invalid_argument("нельзя потратить отрицательную сумму");
    SpendGold(Gold{ amount });
}

void Castle::SpendGold(const Gold& amount) {
    if (amount.GetAmount() > m_gold.GetAmount()) {
        throw InsufficientGoldException{ static_cast<int>(amount.GetAmount()), static_cast<int>(m_gold.GetAmount()) };
    }
    // Вычитаем (пока просто через создание нового Gold)
    m_gold = Gold{ m_gold.GetAmount() - amount.GetAmount() };
    std::cout << "[Castle] Потрачено: " << amount << " (осталось " << m_gold << ")\n";
}

void Castle::CollectTaxes(const Gold& amount) {
    m_gold += amount;
    std::cout << "[Castle] Собраны налоги: +" << amount << " (итого " << m_gold << ")\n";
}

void Castle::CollectTaxFrom(const ITaxable& payer) {
    Gold tax{ payer.CalculateTax() };
    std::cout << "[Castle] Налог с " << payer.GetTaxpayerName() << ": " << tax << "\n";
    CollectTaxes(tax);
}

Barracks& Castle::GetBarracks() {
    return m_barracks;
}

void Castle::PrintStatus() const {
    std::cout << "Замок " << m_name << " | Золото: " << m_gold << " | Бойцов: " << m_barracks.GetSoldierCount() << "\n";
}

std::ostream& operator<<(std::ostream& out, const Castle& castle) {
    return out << "Замок " << castle.m_name << " | Золото: " << castle.m_gold;
}
