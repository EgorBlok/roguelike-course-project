public interface Talisman extends Item {
    // Каждый талисман переопределяет только свой эффект.
    default int modifyDamage(int damage, int roll) {
        return damage;
    }

    default boolean tryDodge(int roll) {
        return false;
    }

    default void onVictory(Hero hero) {
    }

    Talisman copy();
}
