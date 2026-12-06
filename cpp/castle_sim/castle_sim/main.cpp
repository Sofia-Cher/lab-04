#include "Castle.hpp"
#include "Soldier.hpp"
#include "Peasant.hpp"
#include "Merchant.hpp"
#include "Gold.hpp"
#include <iostream>
#include <vector>
#include <map>
#include <list>
#include <algorithm>
#include <functional>
#include <variant>
#include <string>
#include <memory>
#include <ranges>
#include <windows.h>

// ==========================================
// 1. std::variant (Приказы для армии)
// ==========================================
struct Defend { std::string wallSection; };
struct Patrol { int days; };
struct Rest { int hours; };

using Order = std::variant<Defend, Patrol, Rest>;

// Обработка приказа через std::visit (обобщенная лямбда)
void GiveOrder(const Order& order, const std::string& soldierName) {
    std::visit([&soldierName](const auto& concrete) {
        using T = std::decay_t<decltype(concrete)>;
        if constexpr (std::is_same_v<T, Defend>) {
            std::cout << "[Приказ] " << soldierName << " защищает " << concrete.wallSection << ".\n";
        }
        else if constexpr (std::is_same_v<T, Patrol>) {
            std::cout << "[Приказ] " << soldierName << " патрулирует " << concrete.days << " дней.\n";
        }
        else if constexpr (std::is_same_v<T, Rest>) {
            std::cout << "[Приказ] " << soldierName << " отдыхает " << concrete.hours << " часов.\n";
        }
        }, order);
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    std::cout << "===== 1. КОНТЕЙНЕРЫ И АЛГОРИТМЫ (ВЕКТОР) =====\n";
    // Вектор для хранения армии (умные указатели на базовый класс)
    std::vector<std::shared_ptr<Soldier>> army;
    army.push_back(std::make_shared<Soldier>("Иван", "Меч"));
    army.push_back(std::make_shared<Soldier>("Петр", "Копье"));
    army.push_back(std::make_shared<Soldier>("Алексей", "Лук"));

    // Сортировка с помощью лямбды (по имени)
    std::ranges::sort(army, [](const auto& a, const auto& b) {
        return a->GetName() < b->GetName();
        });

    std::cout << "Армия отсортирована по имени:\n";
    for (const auto& s : army) std::cout << s->GetName() << " (" << s->GetKind() << ")\n";

    std::cout << "\n===== 2. СЛОВАРЬ (РЕЕСТР НАСЕЛЕНИЯ) =====\n";
    // Ключ - профессия, значение - количество
    std::map<std::string, int> population = {
        { "Крестьяне", 50 },
        { "Воины", 30 },
        { "Торговцы", 15 }
    };
    // Добавляем нового воина (через оператор [])
    population["Воины"] += 1;

    for (const auto& [prof, count] : population) {
        std::cout << prof << ": " << count << " чел.\n";
    }

    std::cout << "\n===== 3. СПИСОК (ОЧЕРЕДЬ НА ЛЕЧЕНИЕ) =====\n";
    // std::list для частых вставок/удалений
    std::list<std::string> healingQueue = { "Петр", "Алексей" };
    healingQueue.push_back("Иван"); // Раненый встает в конец

    std::cout << "Очередь к лекарю: ";
    for (const auto& name : healingQueue) std::cout << name << " ";
    std::cout << "\n";

    healingQueue.pop_front(); // Вылечили первого
    std::cout << "После лечения: ";
    for (const auto& name : healingQueue) std::cout << name << " ";
    std::cout << "\n";

    std::cout << "\n===== 4. ЛЯМБДЫ И ПОИСК =====\n";
    // Поиск через std::ranges::find_if
    auto it = std::ranges::find_if(army, [](const auto& s) {
        return s->GetProfession() == "Воин" && s->GetName() == "Алексей";
        });
    if (it != army.end()) {
        std::cout << "Найден воин для спецзадания: " << (*it)->GetName() << "\n";
    }

    std::cout << "\n===== 5. ПРИКАЗЫ (std::variant) =====\n";
    Order order1 = Defend{ "Северная стена" };
    Order order2 = Patrol{ 3 };
    Order order3 = Rest{ 8 };

    GiveOrder(order1, "Иван");
    GiveOrder(order2, "Петр");
    GiveOrder(order3, "Алексей");

    std::cout << "\n===== 6. ПОЛИТИКА ЗАМКА (std::function) =====\n";
    // std::function может хранить любую лямбду
    std::function<void()> dailyPolicy;

    dailyPolicy = []() {
        std::cout << "[Политика] Мирный день в замке.\n";
        };
    dailyPolicy(); // Вызов

    dailyPolicy = []() {
        std::cout << "[Политика] Военный совет: готовимся к осаде!\n";
        };
    dailyPolicy(); // Вызов

    return 0;
}