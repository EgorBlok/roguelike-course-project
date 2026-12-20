public final class HealingPotion implements Consumable {
    private static final int HEAL_AMOUNT = 30;

    @Override
    public String getName() {
        return "Зелье лечения";
    }

    @Override
    public String getDescription() {
        return "восстанавливает до " + HEAL_AMOUNT + " HP";
    }

    @Override
    public boolean apply(Hero hero, boolean inBattle) {
        if (!hero.isAlive() || hero.getHealth() == hero.getMaxHealth()) {
            return false;
        }
        hero.heal(HEAL_AMOUNT);
        return true;
    }

    @Override
    public Consumable copy() {
        return new HealingPotion();
    }
}
