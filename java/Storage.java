import java.util.ArrayList;
import java.util.List;

public class Storage<T extends BaseResident> {
    private final List<T> items = new ArrayList<>();

    public void add(T item) { items.add(item); }
    public int size() { return items.size(); }
    public void printAll() {
        for (T item : items) System.out.println(item.describe());
    }
}// LR7 
