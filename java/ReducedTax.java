public class ReducedTax implements TaxPolicy {
    @Override public int taxFor(int income) { return Math.min(income * 5 / 100, 30); }
    @Override public String getName() { return "льготный налог (5%, максимум 30)"; }
}
// LR7 
