#include "Castle.hpp"
#include "Soldier.hpp"
#include "Peasant.hpp"
#include "Merchant.hpp"
#include "Gold.hpp"
#include <iostream>
#include <vector>
#include <map>
#include <list>
#include <array>
#include <span>
#include <algorithm>
#include <functional>
#include <variant>
#include <string>
#include <memory>
#include <ranges>
#include <numeric>

#ifdef _WIN32
// NOMINMAX обязательно ДО windows.h: иначе windows.h определяет макросы
// min и max, которые ломают std::min(...) и std::max(...) из <algorithm>.
#define NOMINMAX
#include <windows.h>
#endif

// ==========================================
// 1. std::variant (Приказы для армии)
// ==========================================
struct Defend { std::string wallSection; };
struct Patrol { int days; };
struct Rest { int hours; };

using Order = std::variant<Defend, Patrol, Rest>;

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

// ==========================================
// 2. std::span — функция, принимающая «окно» на чужие элементы
// ==========================================
// Считает суммарный штраф по списку сумм. Работает и с vector, и с array.
Gold TotalFines(std::span<const Gold> fines) {
    Gold sum{};
    for (const Gold& f : fines) sum += f;
    return sum;
}

// ==========================================
// 3. Класс с std::function в поле и захватом [this]
// ==========================================
// В ЛР 5 поведение налога задавалось интерфейсом ITaxPolicy + классами
// StandardTax/ReducedTax. Если правило — одна функция, его можно хранить
// в std::function прямо в поле, а задавать лямбдой.
class TaxCollector {
private:
    std::string m_label;
    std::function<int(int)> m_policy;   // принимает доход, возвращает налог
public:
    explicit TaxCollector(std::string label, std::function<int(int)> policy)
        : m_label{ std::move(label) }, m_policy{ std::move(policy) } {}

    void SetPolicy(std::function<int(int)> policy) {
        m_policy = std::move(policy);
        std::cout << "[TaxCollector] " << m_label << ": правило изменено.\n";
    }

    // Захват [this]: лямбда обращается к m_label через указатель на объект.
    // Лямбда не должна жить дольше объекта TaxCollector.
    void ReportFor(int income) const {
        int tax = m_policy(income);
        auto log = [this, income, tax]() {
            std::cout << "[TaxCollector] " << m_label
                      << ": доход " << income << ", налог " << tax << "\n";
        };
        log();
    }
};

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    std::cout << "===== 1. КОНТЕЙНЕРЫ И АЛГОРИТМЫ (ВЕКТОР) =====\n";
    std::vector<std::shared_ptr<Soldier>> army;
    army.push_back(std::make_shared<Soldier>("Иван", "Меч"));
    army.push_back(std::make_shared<Soldier>("Петр", "Копье"));
    army.push_back(std::make_shared<Soldier>("Алексей", "Лук"));

    // std::ranges::sort с лямбдой-компаратором
    std::ranges::sort(army, [](const auto& a, const auto& b) {
        return a->GetName() < b->GetName();
        });

    std::cout << "Армия отсортирована по имени:\n";
    for (const auto& s : army) std::cout << s->GetName() << " (" << s->GetKind() << ")\n";

    std::cout << "\n===== 2. СЛОВАРЬ (РЕЕСТР НАСЕЛЕНИЯ) =====\n";
    std::map<std::string, int> population = {
        { "Крестьяне", 50 },
        { "Воины", 30 },
        { "Торговцы", 15 }
    };
    population["Воины"] += 1;

    for (const auto& [prof, count] : population) {
        std::cout << prof << ": " << count << " чел.\n";
    }

    std::cout << "\n===== 3. СПИСОК (ОЧЕРЕДЬ НА ЛЕЧЕНИЕ) =====\n";
    std::list<std::string> healingQueue = { "Петр", "Алексей" };
    healingQueue.push_back("Иван");

    std::cout << "Очередь к лекарю: ";
    for (const auto& name : healingQueue) std::cout << name << " ";
    std::cout << "\n";

    healingQueue.pop_front();
    std::cout << "После лечения: ";
    for (const auto& name : healingQueue) std::cout << name << " ";
    std::cout << "\n";

    std::cout << "\n===== 4. ЛЯМБДЫ И ПОИСК =====\n";
    auto it = std::ranges::find_if(army, [](const auto& s) {
        return s->GetProfession() == "Воин" && s->GetName() == "Алексей";
        });
    if (it != army.end()) {
        std::cout << "Найден воин для спецзадания: " << (*it)->GetName() << "\n";
    }

    // std::find — поиск конкретного значения через operator== (без предиката)
    auto pos = std::ranges::find(healingQueue, std::string{ "Иван" });
    if (pos != healingQueue.end()) {
        std::cout << "find: Иван стоит в очереди на лечение\n";
    }

    // std::copy — копирование диапазона целиком (без условия)
    std::list<std::string> queueCopy;
    std::ranges::copy(healingQueue, std::back_inserter(queueCopy));
    std::cout << "Копия очереди: ";
    for (const auto& n : queueCopy) std::cout << n << " ";
    std::cout << "\n";

    // std::remove + erase — удаление конкретного значения (без предиката)
    // remove переставляет «оставшихся» в начало, erase удаляет хвост.
    auto removedFromQueue = std::ranges::remove(healingQueue, std::string{ "Иван" });
    healingQueue.erase(removedFromQueue.begin(), removedFromQueue.end());
    std::cout << "Очередь после remove(Иван): ";
    for (const auto& n : healingQueue) std::cout << n << " ";
    std::cout << "\n";

    std::cout << "\n===== 5. ПРИКАЗЫ (std::variant) =====\n";
    Order order1 = Defend{ "Северная стена" };
    Order order2 = Patrol{ 3 };
    Order order3 = Rest{ 8 };

    GiveOrder(order1, "Иван");
    GiveOrder(order2, "Петр");
    GiveOrder(order3, "Алексей");

    std::cout << "\n===== 6. ПОЛИТИКА ЗАМКА (std::function в поле) =====\n";
    // Локальная переменная std::function (как в исходном коде)
    std::function<void()> dailyPolicy;

    dailyPolicy = []() {
        std::cout << "[Политика] Мирный день в замке.\n";
        };
    dailyPolicy();

    dailyPolicy = []() {
        std::cout << "[Политика] Военный совет: готовимся к осаде!\n";
        };
    dailyPolicy();

    // std::function в поле класса TaxCollector
    TaxCollector collector{ "Северное крыло", [](int income) { return income * 20 / 100; } };
    collector.ReportFor(120);
    collector.SetPolicy([](int income) { return (std::min)(income * 5 / 100, 30); });
    collector.ReportFor(120);
    collector.ReportFor(400);

    std::cout << "\n===== 7. std::array И std::span =====\n";
    // Три категории звания воина — размер известен при компиляции.
    enum class Rank { Regular, Veteran, Elite };
    const std::array<Gold, 3> DAILY_FINE{ Gold{ 5 }, Gold{ 10 }, Gold{ 20 } };

    // Захватываем DAILY_FINE по ссылке — лямбда видит внешний массив.
    auto fineFor = [&DAILY_FINE](Rank r) { return DAILY_FINE[static_cast<std::size_t>(r)]; };
    std::cout << "Штраф регуляр: " << fineFor(Rank::Regular) << "\n";
    std::cout << "Штраф элита:   " << fineFor(Rank::Elite) << "\n";

    // std::span принимает и array, и vector — одна функция
    std::vector<Gold> finesVec;
    finesVec.push_back(fineFor(Rank::Regular));
    finesVec.push_back(fineFor(Rank::Veteran));
    finesVec.push_back(fineFor(Rank::Elite));
    std::cout << "Сумма штрафов (vector): " << TotalFines(finesVec) << "\n";
    std::cout << "Сумма штрафов (array):  " << TotalFines(DAILY_FINE) << "\n";
    std::cout << "Сумма первых двух:      " << TotalFines(std::span{ finesVec }.first(2)) << "\n";

    std::cout << "\n===== 8. АЛГОРИТМЫ: min/max_element, find, copy, transform =====\n";
    // min_element / max_element — найти воина с самым коротким/длинным именем
    auto byNameLen = [](const auto& a, const auto& b) {
        return a->GetName().size() < b->GetName().size();
        };
    auto shortest = std::ranges::min_element(army, byNameLen);
    auto longest = std::ranges::max_element(army, byNameLen);
    std::cout << "Кратчайшее имя: " << (*shortest)->GetName() << "\n";
    std::cout << "Длиннейшее имя: " << (*longest)->GetName() << "\n";

    // find — поиск конкретного значения через operator==
    // (используем find_if по имени, так как shared_ptr<Soldier> не имеет ==  для строки)
    auto found = std::ranges::find_if(army, [](const auto& s) {
        return s->GetName() == "Иван";
        });
    if (found != army.end()) std::cout << "find: " << (*found)->GetName() << " найден\n";

    // copy_if — собрать всех лучников в отдельный вектор
    std::vector<std::shared_ptr<Soldier>> bowmen;
    std::ranges::copy_if(army, std::back_inserter(bowmen), [](const auto& s) {
        return s->Describe().find("Лук") != std::string::npos;
        });
    std::cout << "Лучников: " << bowmen.size() << "\n";

    // transform — извлечь имена в отдельный вектор
    std::vector<std::string> names;
    std::ranges::transform(army, std::back_inserter(names),
        [](const auto& s) { return s->GetName(); });
    std::cout << "Имена: ";
    for (const auto& n : names) std::cout << n << " ";
    std::cout << "\n";

    // any_of — есть ли в армии лучник
    bool hasBowman = std::ranges::any_of(army, [](const auto& s) {
        return s->Describe().find("Лук") != std::string::npos;
        });
    std::cout << "Есть ли лучник? " << (hasBowman ? "да" : "нет") << "\n";

    std::cout << "\n===== 9. ПРЕДСТАВЛЕНИЯ (std::views) =====\n";
    // Ленивая фильтрация и преобразование: ничего не копируется,
    // вычисление происходит при обходе.
    auto bowmanNames = army
        | std::views::filter([](const auto& s) {
            return s->Describe().find("Лук") != std::string::npos; })
        | std::views::transform([](const auto& s) { return s->GetName(); });

    std::cout << "Имена лучников (через views): ";
    for (const auto& n : bowmanNames) std::cout << n << " ";
    std::cout << "\n";

    std::cout << "\n===== 10. remove_if + erase =====\n";
    // Симулируем ранения: первый в отсортированном списке получает урон
    army[0]->TakeDamage(80);
    std::cout << army[0]->GetName() << " hp: " << army[0]->GetHealth() << "\n";

    // remove_if переставляет «оставшихся» в начало; erase удаляет хвост
    auto removed = std::ranges::remove_if(army, [](const auto& s) {
        return s->GetHealth() < 50;
        });
    army.erase(removed.begin(), removed.end());
    std::cout << "После удаления раненых: " << army.size() << " бойцов\n";
    for (const auto& s : army) std::cout << "  " << s->GetName() << " (hp " << s->GetHealth() << ")\n";

    std::cout << "\n===== 11. ЗАХВАТ ПО ЗНАЧЕНИЮ И ПО ССЫЛКЕ =====\n";
    int threshold = 50;
    // Захват по значению: копия на момент создания лямбды
    auto byValue = [threshold](int hp) { return hp < threshold; };
    // Захват по ссылке: лямбда видит текущее значение
    auto byReference = [&threshold](int hp) { return hp < threshold; };

    threshold = 30;   // меняем после создания лямбд
    std::cout << "threshold = " << threshold << "\n";
    std::cout << "byValue(40):       " << (byValue(40) ? "true" : "false") << "    // сравнивает с 50\n";
    std::cout << "byReference(40):   " << (byReference(40) ? "true" : "false") << "    // сравнивает с 30\n";

    std::cout << "\n===== 12. ОБОБЩЁННАЯ ЛЯМБДА =====\n";
    // Параметр auto делает лямбду шаблоном: одна запись работает с разными типами.
    auto printContainer = [](const auto& container) {
        for (const auto& element : container) std::cout << element << " ";
        std::cout << "\n";
        };
    std::cout << "Имена:       "; printContainer(names);
    std::cout << "Очередь:     "; printContainer(healingQueue);

    // Обобщённая лямбда в std::visit: один код для всех типов приказа.
    // Выводит имя типа variant-значения через if constexpr.
    auto typeName = [](const auto& concrete) -> std::string {
        using T = std::decay_t<decltype(concrete)>;
        if constexpr (std::is_same_v<T, Defend>) return "Defend";
        else if constexpr (std::is_same_v<T, Patrol>) return "Patrol";
        else return "Rest";
        };
    std::cout << "Тип приказа order1: ";
    std::visit([&typeName](const auto& c) { std::cout << typeName(c) << "\n"; }, order1);

    return 0;
}
