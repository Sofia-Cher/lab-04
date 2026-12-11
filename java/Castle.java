public class Castle {
    private final String name;
    private Gold gold;
    private final Barracks barracks;

    public Castle(String name, long goldAmount, String barracksName, int capacity) {
        this.name = name;
        this.gold = new Gold(goldAmount);
        this.barracks = new Barracks(barracksName, capacity);
        System.out.println("[Castle] Основан замок: " + name + " (золото: " + goldAmount + ")");
    }

    public void spendGold(int amount) {
        spendGold(new Gold(amount));
    }

    public void spendGold(Gold amount) {
        if (amount.getAmount() > gold.getAmount()) {
            throw new InsufficientGoldException((int) amount.getAmount(), (int) gold.getAmount());
        }
        this.gold = new Gold(gold.getAmount() - amount.getAmount());
        System.out.println("[Castle] Потрачено: " + amount + " (осталось " + gold + ")");
    }

    public Barracks getBarracks() { return barracks; }

    @Override
    public String toString() {
        return "Замок " + name + " | Золото: " + gold;
    }
}
// LR7 
