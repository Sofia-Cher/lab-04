public class StandardTax implements TaxPolicy {
    @Override public int taxFor(int income) { return income * 20 / 100; }
    @Override public String getName() { return "обычный налог (20%)"; }
}
// LR7 
