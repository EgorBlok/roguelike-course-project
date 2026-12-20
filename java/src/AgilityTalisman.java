public final class AgilityTalisman implements Talisman {
    private static final int DODGE_CHANCE = 20;

    @Override
    public String getName() {
        return "Ловкость";
    }

    @Override
    public String getDescription() {
        return "шанс уклонения " + DODGE_CHANCE + "%";
    }

    @Override
    public boolean tryDodge(int roll) {
        return roll <= DODGE_CHANCE;
    }

    @Override
    public Talisman copy() {
        return new AgilityTalisman();
    }
}
