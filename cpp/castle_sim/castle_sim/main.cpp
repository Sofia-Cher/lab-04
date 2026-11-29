#include "Castle.hpp"
#include "Soldier.hpp"
#include "Peasant.hpp"
#include "Gold.hpp"
#include "Storage.hpp"
#include <iostream>
#include <stdexcept>
#include <concepts>
#ifdef _WIN32
#include <windows.h>
#endif

// Шаблон функции с концептом
template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

template <Numeric T>
[[nodiscard]] double Percent(T part, T whole) {
    if (whole == 0) throw std::invalid_argument("Percent: whole == 0");
    return 100.0 * static_cast<double>(part) / static_cast<double>(whole);
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    std::cout << "===== 1. ПЕРЕГРУЗКА ФУНКЦИЙ =====\n";
    Castle castle("Каменный", 1000, "Главная", 2);
    castle.SpendGold(100);          // Вызов версии с int
    castle.SpendGold(Gold{ 50 });   // Вызов версии с Gold

    std::cout << "\n===== 2. ПЕРЕГРУЗКА ОПЕРАТОРОВ =====\n";
    Gold fine{ 10 };
    Gold deposit{ 250 };
    Gold total = fine * 12 + deposit;
    std::cout << "Штраф: " << fine << ", Залог: " << deposit << "\n";
    std::cout << "Итого: " << total << "\n";
    std::cout << "fine < deposit? " << std::boolalpha << (fine < deposit) << "\n";

    std::cout << "\n===== 3. ДРУЖЕСТВЕННЫЕ ФУНКЦИИ =====\n";
    std::cout << castle << "\n";  // Оператор << для Castle

    std::cout << "\n===== 4. ШАБЛОН ФУНКЦИИ =====\n";
    std::cout << "Процент (3 из 12): " << Percent(3, 12) << "%\n";
    std::cout << "Процент (1.5 из 6.0): " << Percent(1.5, 6.0) << "%\n";

    std::cout << "\n===== 5. ШАБЛОН КЛАССА =====\n";
    Storage<Soldier> soldiers;
    soldiers.Add(std::make_shared<Soldier>("Иван", "Меч"));
    soldiers.Add(std::make_shared<Soldier>("Петр", "Копье"));
    std::cout << "Солдат в хранилище: " << soldiers.Size() << "\n";
    soldiers.PrintAll();

    return 0;
}
