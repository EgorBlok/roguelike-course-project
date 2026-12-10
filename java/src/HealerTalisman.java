public final class HealerTalisman implements Talisman {
    private static final int HEAL_AMOUNT = 15;

    @Override
    public String getName() {
        return "Лекарь";
    }

    @Override
    public int modifyDamage(int damage, int roll) {
        return damage;
    }

    @Override
    public void onVictory(Hero hero) {
        if (hero.isAlive() && hero.getHealth() < hero.getMaxHealth()) {
            hero.heal(HEAL_AMOUNT);
        }
    }

    @Override
    public Talisman copy() {
        return new HealerTalisman();
    }
}
