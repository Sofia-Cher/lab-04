public abstract class BaseResident {
    private static int totalResidents = 0;
    private final String name;
    private int health;
    protected int satiety;

    public BaseResident(String name) {
        this.name = name;
        this.health = 100;
        this.satiety = 100;
        totalResidents++;
        System.out.println("[BaseResident] Создан житель: " + name);
    }

    public abstract String getProfession();
    public abstract void work();
    public String describe() { return "Житель " + name + " (Здоровье: " + health + ")"; }
    public static String getKind() { return "житель"; }
    public static int getTotalResidents() { return totalResidents; }
    public String getName() { return name; }
}
// LR7 
