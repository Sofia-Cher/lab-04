import java.util.ArrayList;
import java.util.List;

// <T extends BaseResident> означает, что хранить можно только наследников BaseResident
public class Storage<T extends BaseResident> {
    private final List<T> items = new ArrayList<>();

    public void add(T item) {
        items.add(item);
    }

    public int size() {
        return items.size();
    }

    public T get(int index) {
        if (index >= items.size()) {
            throw new IndexOutOfBoundsException("Storage: индекс вне диапазона");
        }
        return items.get(index);
    }

    public void printAll() {
        for (T item : items) {
            System.out.println(item.describe());
        }
    }
}