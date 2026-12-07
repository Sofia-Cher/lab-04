public class Soldier extends BaseResident implements Comparable<Soldier> {
    private String weapon;

    public Soldier(String name, String weapon) {
        super(name);
        this.weapon = weapon;
        System.out.println("[Soldier] Воин " + name + " вооружен: " + weapon);
    }

    @Override public String getProfession() { return "Воин"; }
    @Override public void work() { System.out.println(getName() + " тренируется с " + weapon + "."); }
    @Override public String describe() { return super.describe() + " | Оружие: " + weapon; }
    public static String getKind() { return "воин"; }
    
    @Override
    public int compareTo(Soldier other) {
        return getName().compareTo(other.getName());
    }
}
// LR7 
