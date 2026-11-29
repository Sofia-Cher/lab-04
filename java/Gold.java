public class Gold {
    private long amount;

    public Gold(long amount) {
        this.amount = amount;
    }

    public long getAmount() {
        return amount;
    }

    // Аналог operator+
    public Gold plus(Gold other) {
        return new Gold(this.amount + other.amount);
    }

    // Аналог operator*
    public Gold times(int count) {
        return new Gold(this.amount * count);
    }

    // Аналог operator== (через equals)
    @Override
    public boolean equals(Object obj) {
        if (this == obj) return true;
        if (!(obj instanceof Gold other)) return false;
        return amount == other.amount;
    }

    // Аналог operator<< (через toString)
    @Override
    public String toString() {
        return amount + " золотых";
    }
}