public final class Boss extends Enemy {
    public Boss(String name, int maxHealth, int attack) {
        super(name, maxHealth, attack, new EnemyAbility(EnemyAbility.Type.CRITICAL_HIT, 25));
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
    public Boss cloneCharacter() {
        return new Boss(this);
    }
}
