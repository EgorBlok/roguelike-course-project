public abstract class BaseCharacter {
    private static int createdCount = 0;
    private final int id;
    private final String name;
    private final int maxHealth;
    private int health;
    private final int attack;

    protected BaseCharacter(String name, int maxHealth, int attack) {
        if (maxHealth <= 0 || attack <= 0) {
            throw new GameRuleException("Здоровье и атака должны быть положительными");
        }
        this.id = ++createdCount;
        this.name = name == null || name.isEmpty() ? "Без имени" : name;
        this.maxHealth = maxHealth;
        this.health = maxHealth;
        this.attack = attack;
    }

    protected BaseCharacter(BaseCharacter other) {
        this(other.name, other.maxHealth, other.attack);
        this.health = other.health;
    }

    public void takeDamage(int damage) {
        if (!isAlive()) {
            throw new GameRuleException("Персонаж уже побеждён");
        }
        if (damage <= 0) {
            throw new GameRuleException("Урон должен быть положительным");
        }
        health = Math.max(0, health - damage);
    }

    protected void restoreHealth(int amount) {
        if (!isAlive() || amount <= 0) {
            throw new GameRuleException("Восстановление здоровья невозможно");
        }
        health += Math.min(amount, maxHealth - health);
    }

    public boolean isAlive() {
        return health > 0;
    }

    // roll - случайное число от 1 до 100 для проверки способности.
    public abstract int calculateAttack(int roll);

    public boolean tryDodge(int roll) {
        return false;
    }

    public final String getName() {
        return name;
    }

    public int getHealth() {
        return health;
    }

    public int getMaxHealth() {
        return maxHealth;
    }

    public int getAttack() {
        return attack;
    }

    public int getId() {
        return id;
    }

    public abstract String getRole();
    public abstract BaseCharacter cloneCharacter();

    public String describe() {
        return getRole() + ": " + name + ", HP: " + health + "/" + maxHealth
                + ", атака: " + getAttack();
    }

    @Override
    public String toString() {
        return describe();
    }
}
