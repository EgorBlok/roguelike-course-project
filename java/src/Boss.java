public final class Boss extends Enemy {
    public Boss(String name, int maxHealth, int attack) {
        super(name, maxHealth, attack);
    }

    public Boss(Boss other) {
        super(other);
    }

    @Override
    public int getReward() {
        return 50;
    }

    @Override
    public String getRole() {
        return "Босс";
    }

    @Override
    public String describe() {
        return "Босс: " + getBaseInfo();
    }

    @Override
    public Boss cloneCharacter() {
        return new Boss(this);
    }
}
