import java.util.Objects;

public class Enemy extends BaseCharacter implements Rewardable, Comparable<Enemy> {
    public Enemy() {
        this("Безымянный противник", 30, 5);
    }

    public Enemy(String name, int maxHealth, int attack) {
        super(name == null || name.isEmpty() ? "Неизвестный противник" : name,
                maxHealth, attack);
    }

    public Enemy(Enemy other) {
        super(other);
    }

    public Enemy shallowCopy() {
        Enemy copy = cloneCharacter();
        copy.shareHealthWith(this);
        return copy;
    }

    public int attack() {
        if (!isAlive()) {
            throw new GameRuleException("Побеждённый враг не может атаковать");
        }
        return getAttack();
    }

    @Override
    public int getReward() {
        return 10;
    }

    public static String getKind() {
        return "Враг";
    }

    @Override
    public String getRole() {
        return "Противник";
    }

    @Override
    public String describe() {
        return "Враг: " + getBaseInfo();
    }

    @Override
    public Enemy cloneCharacter() {
        return new Enemy(this);
    }

    @Override
    public void showInfo() {
        System.out.println(describe());
    }

    @Override
    public int compareTo(Enemy other) {
        int result = Integer.compare(getMaxHealth(), other.getMaxHealth());
        if (result != 0) {
            return result;
        }
        result = getName().compareTo(other.getName());
        if (result != 0) {
            return result;
        }
        result = Integer.compare(getAttack(), other.getAttack());
        if (result != 0) {
            return result;
        }
        return getClass().getName().compareTo(other.getClass().getName());
    }

    @Override
    public boolean equals(Object obj) {
        if (this == obj) {
            return true;
        }
        if (obj == null || getClass() != obj.getClass()) {
            return false;
        }
        Enemy other = (Enemy) obj;
        return getMaxHealth() == other.getMaxHealth()
                && getAttack() == other.getAttack()
                && getName().equals(other.getName());
    }

    @Override
    public int hashCode() {
        return Objects.hash(getName(), getMaxHealth(), getAttack());
    }
}
