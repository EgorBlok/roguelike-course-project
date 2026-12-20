public final class AttackPotion implements Consumable {
    private static final int ATTACK_BONUS = 5;

    @Override
    public String getName() {
        return "Зелье силы";
    }

    @Override
    public String getDescription() {
        return "+" + ATTACK_BONUS + " к атаке до конца боя";
    }

    @Override
    public boolean apply(Hero hero, boolean inBattle) {
        if (!inBattle || !hero.isAlive()) {
            return false;
        }
        hero.boostAttack(ATTACK_BONUS);
        return true;
    }

    @Override
    public Consumable copy() {
        return new AttackPotion();
    }
}
