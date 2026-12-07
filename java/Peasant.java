public final class Peasant extends BaseResident implements Taxable {
    private final int income;
    private TaxPolicy policy;

    public Peasant(String name, int income, TaxPolicy policy) {
        super(name);
        this.income = income;
        this.policy = policy;
        System.out.println("[Peasant] Крестьянин " + name + " готов (доход " + income + ").");
    }

    @Override public String getProfession() { return "Крестьянин"; }
    @Override public void work() { System.out.println(getName() + " пашет землю."); }
    @Override public int calculateTax() { return policy.taxFor(income); }
    @Override public String getTaxpayerName() { return getName(); }

    public void setPolicy(TaxPolicy policy) {
        this.policy = policy;
        System.out.println("[Peasant] " + getName() + ": новое правило - " + policy.getName());
    }
}
// LR7 
