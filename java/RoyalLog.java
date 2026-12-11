public class RoyalLog implements AutoCloseable {
    public RoyalLog(String title) { System.out.println("[Журнал] \"" + title + "\" открыт"); }
    public void write(String msg) { System.out.println("[Журнал] " + msg); }
    @Override public void close() { System.out.println("[Журнал] закрыт"); }
}
// LR7 
