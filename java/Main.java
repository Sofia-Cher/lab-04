import java.util.*;

public class Main {

    // ==========================================
    // 1. Аналог std::variant (Приказы для армии)
    // ==========================================
    sealed interface Order permits Defend, Patrol, Rest {}
    record Defend(String wallSection) implements Order {}
    record Patrol(int days) implements Order {}
    record Rest(int hours) implements Order {}

    // Обработка приказа (аналог std::visit)
    static void giveOrder(Order order, String soldierName) {
        switch (order) {
            case Defend d -> System.out.println("[Приказ] " + soldierName + " защищает " + d.wallSection() + ".");
            case Patrol p -> System.out.println("[Приказ] " + soldierName + " патрулирует " + p.days() + " дней.");
            case Rest r -> System.out.println("[Приказ] " + soldierName + " отдыхает " + r.hours() + " часов.");
        }
    }

    public static void main(String[] args) {
        System.out.println("===== 1. КОЛЛЕКЦИИ И АЛГОРИТМЫ (LIST) =====");
        // List (аналог std::vector)
        List<Soldier> army = new ArrayList<>();
        army.add(new Soldier("Иван", "Меч"));
        army.add(new Soldier("Петр", "Копье"));
        army.add(new Soldier("Алексей", "Лук"));

        // Сортировка через Stream API
        List<Soldier> sortedArmy = army.stream()
                .sorted(Comparator.comparing(BaseResident::getName))
                .toList();

        System.out.println("Армия отсортирована по имени:");
        sortedArmy.forEach(s -> System.out.println(s.getName() + " (" + s.getKind() + ")"));

        System.out.println("\n===== 2. СЛОВАРЬ (РЕЕСТР НАСЕЛЕНИЯ) =====");
        // Map (аналог std::map)
        Map<String, Integer> population = new HashMap<>();
        population.put("Крестьяне", 50);
        population.put("Воины", 30);
        population.put("Торговцы", 15);
        
        // Добавляем нового воина
        population.merge("Воины", 1, Integer::sum);

        for (Map.Entry<String, Integer> entry : population.entrySet()) {
            System.out.println(entry.getKey() + ": " + entry.getValue() + " чел.");
        }

        System.out.println("\n===== 3. СПИСОК (ОЧЕРЕДЬ НА ЛЕЧЕНИЕ) =====");
        // LinkedList (аналог std::list)
        LinkedList<String> healingQueue = new LinkedList<>();
        healingQueue.add("Петр");
        healingQueue.add("Алексей");
        healingQueue.addLast("Иван"); // Раненый встает в конец

        System.out.println("Очередь к лекарю: " + String.join(" ", healingQueue));
        
        healingQueue.removeFirst(); // Вылечили первого
        System.out.println("После лечения: " + String.join(" ", healingQueue));

        System.out.println("\n===== 4. ЛЯМБДЫ И ПОИСК =====");
        // Поиск через Stream API (аналог find_if)
        Optional<Soldier> found = army.stream()
                .filter(s -> s.getName().equals("Алексей"))
                .findFirst();
        
        found.ifPresent(s -> System.out.println("Найден воин для спецзадания: " + s.getName()));

        System.out.println("\n===== 5. ПРИКАЗЫ (sealed interface) =====");
        giveOrder(new Defend("Северная стена"), "Иван");
        giveOrder(new Patrol(3), "Петр");
        giveOrder(new Rest(8), "Алексей");

        System.out.println("\n===== 6. ПОЛИТИКА ЗАМКА (аналог std::function) =====");
        // Аналог std::function — функциональный интерфейс Runnable
        Runnable dailyPolicy;

        dailyPolicy = () -> System.out.println("[Политика] Мирный день в замке.");
        dailyPolicy.run();

        dailyPolicy = () -> System.out.println("[Политика] Военный совет: готовимся к осаде!");
        dailyPolicy.run();
    }
}