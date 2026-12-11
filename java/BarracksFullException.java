public class BarracksFullException extends RuntimeException {
    public BarracksFullException(String name, int capacity) {
        super("казарма " + name + " переполнена (вместимость " + capacity + ")");
    }
}
// LR7 
