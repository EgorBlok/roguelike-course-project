public interface Consumable extends Item {
    boolean apply(Hero hero, boolean inBattle);
    Consumable copy();
}
