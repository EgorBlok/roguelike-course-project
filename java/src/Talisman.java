public interface Talisman {
    String getName();
    int modifyDamage(int damage, int roll);
    void onVictory(Hero hero);
    Talisman copy();
}
