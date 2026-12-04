public final class BerserkerTalisman implements Talisman {
    private static final int CRIT_CHANCE = 30;
    private static final int CRIT_MULTIPLIER = 2;

    @Override
    public String getName() {
        return "Берсерк";
    }

    @Override
    public int modifyDamage(int damage, int roll) {
        if (roll > CRIT_CHANCE) {
            return damage;
        }
        if (damage > Integer.MAX_VALUE / CRIT_MULTIPLIER) {
            return Integer.MAX_VALUE;
        }
        return damage * CRIT_MULTIPLIER;
    }

    @Override
    public void onVictory(Hero hero) {
        // У Берсерка нет эффекта после победы.
    }

    @Override
    public Talisman copy() {
        return new BerserkerTalisman();
    }
}
