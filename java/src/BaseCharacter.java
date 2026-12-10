public abstract class BaseCharacter {
    private static class HealthState {
        private final int maxHealth;
        private int health;

        private HealthState(int maxHealth) {
            this.maxHealth = maxHealth;
            this.health = maxHealth;
        }

        private HealthState(HealthState other) {
            this.maxHealth = other.maxHealth;
            this.health = other.health;
        }
    }

    private static int createdCount = 0;
    private final int id;
    private final String name;
    private final int attack;
    private HealthState healthState;

    protected BaseCharacter(String name, int maxHealth, int attack) {
        if (maxHealth <= 0 || attack <= 0) {
            throw new GameRuleException("Здоровье и атака должны быть положительными");
        }
        this.id = nextId();
        this.name = name == null || name.isEmpty() ? "Без имени" : name;
        this.attack = attack;
        this.healthState = new HealthState(maxHealth);
    }

    protected BaseCharacter(BaseCharacter other) {
        this.id = nextId();
        this.name = other.name;
        this.attack = other.attack;
        this.healthState = new HealthState(other.healthState);
    }

    private static int nextId() {
        return ++createdCount;
    }

    public static int getCreatedCount() {
        return createdCount;
    }

    public void takeDamage(int damage) {
        if (!isAlive()) {
            throw new GameRuleException("Персонаж уже побеждён");
        }
        if (damage <= 0) {
            throw new GameRuleException("Урон должен быть положительным");
        }
        healthState.health = Math.max(0, healthState.health - damage);
    }

    protected void restoreHealth(int amount) {
        if (!isAlive() || amount <= 0) {
            throw new GameRuleException("Восстановление здоровья невозможно");
        }
        healthState.health += Math.min(amount, getMaxHealth() - getHealth());
    }

    protected void shareHealthWith(BaseCharacter other) {
        this.healthState = other.healthState;
    }

    protected String getBaseInfo() {
        return "Имя: " + name + ", HP: " + getHealth()
                + "/" + getMaxHealth() + ", атака: " + attack;
    }

    public boolean isAlive() {
        return getHealth() > 0;
    }

    public final String getName() {
        return name;
    }

    public int getHealth() {
        return healthState.health;
    }

    public int getMaxHealth() {
        return healthState.maxHealth;
    }

    public int getAttack() {
        return attack;
    }

    public int getId() {
        return id;
    }

    // Статический метод выбирается по типу класса, а не объекта.
    public static String getKind() {
        return "Персонаж";
    }

    public String describe() {
        return "Персонаж №" + id + ": " + getBaseInfo();
    }

    @Override
    public String toString() {
        return describe();
    }

    public abstract String getRole();
    public abstract BaseCharacter cloneCharacter();
    public abstract void showInfo();
}
