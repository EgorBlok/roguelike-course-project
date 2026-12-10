import java.util.Random;

public final class Hero extends BaseCharacter {
    private static final Random RANDOM = new Random();
    private Coins coins = new Coins();
    private final Inventory inventory;
    private Enemy enemy;

    public Hero(String name, int maxHealth, int attack) {
        super(name == null || name.isEmpty() ? "Безымянный герой" : name,
                maxHealth, attack);
        this.inventory = new Inventory();
    }

    public Hero(Hero other) {
        super(other);
        this.coins = other.coins;
        this.inventory = new Inventory(other.inventory);
        this.enemy = other.enemy;
    }

    public void heal(int amount) {
        if (!isAlive() || amount <= 0 || getHealth() == getMaxHealth()) {
            throw new GameRuleException("Лечение невозможно");
        }
        restoreHealth(amount);
    }

    public void attackEnemy() {
        attackEnemy(RANDOM.nextInt(100) + 1);
    }

    public void attackEnemy(int roll) {
        if (!isAlive()) {
            throw new GameRuleException("Погибший герой не может атаковать");
        }
        if (enemy == null || !enemy.isAlive()) {
            throw new GameRuleException("Нет живого противника");
        }
        if (roll < 1 || roll > 100) {
            throw new GameRuleException("Результат проверки шанса должен быть от 1 до 100");
        }
        int damage = getAttack();
        Talisman talisman = inventory.getActiveTalisman();
        if (talisman != null) {
            damage = talisman.modifyDamage(damage, roll);
        }
        enemy.takeDamage(damage);
        System.out.print(getName() + " атакует " + enemy.getName() + ": " + damage + " урона");
        if (damage > getAttack()) {
            System.out.print(" (критический удар)");
        }
        System.out.println(", HP врага: " + enemy.getHealth());
    }

    public void setEnemy(Enemy enemy) {
        this.enemy = enemy;
    }

public void addCoins(int amount) {
    if (amount <= 0) {
        throw new GameRuleException(
                "Недопустимое количество монет");
    }

    coins = coins.plus(new Coins(amount));
}

    public boolean addItem(String name) {
        return inventory.addItem(name);
    }

    public boolean removeItem(String name) {
        return inventory.removeItem(name);
    }

    public boolean equipTalisman(Talisman talisman) {
        return inventory.equipTalisman(talisman);
    }

    public int getItemsCount() {
        return inventory.getItemsCount();
    }

    public String getTalisman() {
        return inventory.getTalisman();
    }

    public int getCoins() {
        return coins.getAmount();
    }

    public Inventory getInventory() {
        return inventory;
    }

    @Override
    public String getRole() {
        return "Герой";
    }

    @Override
    public String describe() {
        return super.describe() + ", монеты: " + getCoins();
    }

    @Override
    public Hero cloneCharacter() {
        return new Hero(this);
    }

    @Override
    public void showInfo() {
        System.out.println(describe());
        inventory.showInfo();
    }
}
