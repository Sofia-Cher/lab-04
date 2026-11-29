#pragma once
#include <iostream>
#include <compare>

class Gold {
private:
    long long m_amount{ 0 };

public:
    Gold() = default;
    explicit Gold(long long amount) : m_amount(amount) {}

    long long GetAmount() const { return m_amount; } // Добавили, чтобы Castle мог вычитать

    Gold& operator+=(const Gold& other) {
        m_amount += other.m_amount;
        return *this;
    }

    friend Gold operator+(Gold left, const Gold& right) {
        left += right;
        return left;
    }

    friend Gold operator*(Gold price, int count) {
        price.m_amount *= count;
        return price;
    }
    friend Gold operator*(int count, Gold price) {
        return price * count;
    }

    auto operator<=>(const Gold&) const = default;

    friend std::ostream& operator<<(std::ostream& out, const Gold& money) {
        return out << money.m_amount << " золотых";
    }
};