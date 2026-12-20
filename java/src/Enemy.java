public class Enemy extends BaseCharacter implements Rewardable {
    private final EnemyAbility ability;

    public Enemy(String name, int maxHealth, int attack) {
        this(name, maxHealth, attack, new EnemyAbility());
    }

    public Enemy(String name, int maxHealth, int attack, EnemyAbility ability) {
        super(name, maxHealth, attack);
        if (ability == null) {
            throw new GameRuleException("Не задана способность противника");
        }
        this.ability = ability;
    }

    public Enemy(Enemy other) {
        super(other);
        this.ability = other.ability;
    }

    @Override
    public int calculateAttack(int roll) {
        return ability.modifyDamage(getAttack(), roll);
    }

    @Override
    public boolean tryDodge(int roll) {
        return ability.tryDodge(roll);
    }

    @Override
    public int getReward() {
        return 10;
    }

    @Override
    public String getRole() {
        return "Противник";
    }

    @Override
    public String describe() {
        return super.describe() + "  |  " + ability.describe();
    }

    @Override
    public Enemy cloneCharacter() {
        return new Enemy(this);
    }
}
