public final class HealerTalisman implements Talisman {
    private static final int HEAL_AMOUNT = 15;

    @Override
    public String getName() {
        return "Лекарь";
    }

    @Override
    public String getDescription() {
        return "восстанавливает до " + HEAL_AMOUNT + " HP после победы";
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
