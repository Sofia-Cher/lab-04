#pragma once
#include <vector>
#include <memory>
#include <stdexcept>
#include <iostream>

template <typename T>
class Storage {
private:
    std::vector<std::shared_ptr<T>> m_items;

public:
    void Add(std::shared_ptr<T> item) {
        m_items.push_back(item);
    }

    size_t Size() const {
        return m_items.size();
    }

    std::shared_ptr<T> Get(size_t index) const {
        if (index >= m_items.size()) {
            throw std::out_of_range("Storage: индекс вне диапазона");
        }
        return m_items[index];
    }

    void PrintAll() const {
        for (const auto& item : m_items) {
            std::cout << item->Describe() << "\n";
        }
    }
};