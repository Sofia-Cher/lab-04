import java.util.*;
import java.util.stream.Collectors;

public class Main {
    sealed interface Order permits Defend, Patrol, Rest {}
    record Defend(String wallSection) implements Order {}
    record Patrol(int days) implements Order {}
    record Rest(int hours) implements Order {}

    static void giveOrder(Order order, String soldierName) {
        switch (order) {
            case Defend d -> System.out.println("[Приказ] " + soldierName + " защищает " + d.wallSection() + ".");
            case Patrol p -> System.out.println("[Приказ] " + soldierName + " патрулирует " + p.days() + " дней.");
            case Rest r -> System.out.println("[Приказ] " + soldierName + " отдыхает " + r.hours() + " часов.");
        }
    }

    public static void main(String[] args) {
        System.out.println("===== 1. КОЛЛЕКЦИИ И АЛГОРИТМЫ (LIST) =====");
        List<Soldier> army = new ArrayList<>();
        army.add(new Soldier("Иван", "Меч"));
        army.add(new Soldier("Петр", "Копье"));
        army.add(new Soldier("Алексей", "Лук"));

        List<Soldier> sortedArmy = army.stream()
                .sorted(Comparator.comparing(BaseResident::getName))
                .toList();

        System.out.println("Армия отсортирована по имени:");
        sortedArmy.forEach(s -> System.out.println(s.getName() + " (" + s.getKind() + ")"));

        System.out.println("\n===== 2. СЛОВАРЬ (РЕЕСТР НАСЕЛЕНИЯ) =====");
        Map<String, Integer> population = new HashMap<>();
        population.put("Крестьяне", 50);
        population.put("Воины", 30);
        population.put("Торговцы", 15);
        population.merge("Воины", 1, Integer::sum);

        for (Map.Entry<String, Integer> entry : population.entrySet()) {
            System.out.println(entry.getKey() + ": " + entry.getValue() + " чел.");
        }

        System.out.println("\n===== 3. СПИСОК (ОЧЕРЕДЬ НА ЛЕЧЕНИЕ) =====");
        LinkedList<String> healingQueue = new LinkedList<>();
        healingQueue.add("Петр");
        healingQueue.add("Алексей");
        healingQueue.addLast("Иван");

        System.out.println("Очередь к лекарю: " + String.join(" ", healingQueue));
        healingQueue.removeFirst();
        System.out.println("После лечения: " + String.join(" ", healingQueue));

        System.out.println("\n===== 4. ЛЯМБДЫ И ПОИСК =====");
        Optional<Soldier> found = army.stream()
                .filter(s -> s.getName().equals("Алексей"))
                .findFirst();
        found.ifPresent(s -> System.out.println("Найден воин для спецзадания: " + s.getName()));

        System.out.println("\n===== 5. ПРИКАЗЫ (sealed interface) =====");
        giveOrder(new Defend("Северная стена"), "Иван");
        giveOrder(new Patrol(3), "Петр");
        giveOrder(new Rest(8), "Алексей");

        System.out.println("\n===== 6. ПОЛИТИКА ЗАМКА (аналог std::function) =====");
        Runnable dailyPolicy;
        dailyPolicy = () -> System.out.println("[Политика] Мирный день в замке.");
        dailyPolicy.run();

        dailyPolicy = () -> System.out.println("[Политика] Военный совет: готовимся к осаде!");
        dailyPolicy.run();
    }
}
