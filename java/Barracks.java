import java.util.ArrayList;
import java.util.List;

public class Barracks {
    private final String name;
    private final int capacity;
    private final List<BaseResident> soldiers;

    public Barracks(String name, int capacity) {
        this.name = name;
        this.capacity = capacity;
        this.soldiers = new ArrayList<>();
        System.out.println("[Barracks] Построена казарма: " + name + " (вместимость " + capacity + ")");
    }

    public void recruit(BaseResident resident) {
        if (resident == null) throw new IllegalArgumentException("нельзя зачислить пустого жителя");
        if (soldiers.size() >= capacity) throw new BarracksFullException(name, capacity);
        soldiers.add(resident);
        System.out.println("[Barracks] " + resident.getName() + " зачислен в " + name);
    }

    public int getSoldierCount() { return soldiers.size(); }
}
// LR7 
