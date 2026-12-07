public class Main {
    public static <T extends Number> double percent(T part, T whole) {
        return 100.0 * part.doubleValue() / whole.doubleValue();
    }

    public static void main(String[] args) {
        System.out.println("===== 1. АБСТРАКТНЫЙ КЛАСС И НАСЛЕДНИКИ =====");
        Soldier soldier = new Soldier("Иван", "Меч");
        Castle castle = new Castle("Каменный", 1000, "Главная", 2);

        System.out.println("\n===== 2. ПЕРЕГРУЗКА МЕТОДОВ (ЛР6) =====");
        castle.spendGold(100);
        castle.spendGold(new Gold(50));

        System.out.println("\n===== 3. ПЕРЕГРУЗКА (Аналог через методы) =====");
        Gold fine = new Gold(10);
        Gold deposit = new Gold(250);
        Gold total = fine.times(12).plus(deposit);
        System.out.println("Штраф: " + fine + ", Залог: " + deposit);
        System.out.println("Итого: " + total);

        System.out.println("\n===== 4. ДРУЖЕСТВЕННЫЕ ФУНКЦИИ (toString) =====");
        System.out.println(castle);

        System.out.println("\n===== 5. ШАБЛОН ФУНКЦИИ (Generics) =====");
        System.out.println("Процент (3 из 12): " + percent(3, 12) + "%");

        System.out.println("\n===== 6. ШАБЛОН КЛАССА (Generics) =====");
        Storage<Soldier> soldiers = new Storage<>();
        soldiers.add(new Soldier("Иван", "Меч"));
        soldiers.add(new Soldier("Петр", "Копье"));
        System.out.println("Солдат в хранилище: " + soldiers.size());
        soldiers.printAll();
    }
}
// LR7 
