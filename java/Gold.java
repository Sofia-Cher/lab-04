public class Gold {
    private long amount;

    public Gold(long amount) { this.amount = amount; }
    public long getAmount() { return amount; }
    public Gold plus(Gold other) { return new Gold(this.amount + other.amount); }
    public Gold times(int count) { return new Gold(this.amount * count); }
    
    @Override
    public String toString() { return amount + " золотых"; }
}// LR7 
