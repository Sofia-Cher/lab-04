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
        if (amount < 0) throw new IllegalArgumentException("нельзя потратить отрицательную сумму");
        spendGold(new Gold(amount));
    }

    public void spendGold(Gold amount) {
        if (amount.getAmount() > gold.getAmount()) {
            throw new InsufficientGoldException((int) amount.getAmount(), (int) gold.getAmount());
        }
        this.gold = new Gold(gold.getAmount() - amount.getAmount());
        System.out.println("[Castle] Потрачено: " + amount + " (осталось " + gold + ")");
    }

    public void collectTaxes(Gold amount) {
        this.gold = gold.plus(amount);
        System.out.println("[Castle] Собраны налоги: +" + amount + " (итого " + gold + ")");
    }

    public void collectTaxFrom(Taxable payer) {
        Gold tax = new Gold(payer.calculateTax());
        System.out.println("[Castle] Налог с " + payer.getTaxpayerName() + ": " + tax);
        collectTaxes(tax);
    }

    public Barracks getBarracks() { return barracks; }

    public void printStatus() {
        System.out.println("Замок " + name + " | Золото: " + gold + " | Бойцов: " + barracks.getSoldierCount());
    }

    @Override
    public String toString() {
        return "Замок " + name + " | Золото: " + gold;
    }
}