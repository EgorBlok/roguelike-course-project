public final class Hero extends BaseCharacter {
    private Coins coins = new Coins();
    private final Inventory inventory;
    private int attackBonus;

    public Hero(String name, int maxHealth, int attack) {
        super(name == null || name.isEmpty() ? "Безымянный герой" : name,
                maxHealth, attack);
        this.inventory = new Inventory();
    }

    public Hero(Hero other) {
        super(other);
        this.coins = other.coins;
        this.attackBonus = other.attackBonus;
        this.inventory = new Inventory(other.inventory);
    }

    @Override
    public int getAttack() {
        return super.getAttack() + attackBonus;
    }

    @Override
    public int calculateAttack(int roll) {
        Talisman talisman = inventory.getActiveTalisman();
        if (talisman != null) {
            return talisman.modifyDamage(getAttack(), roll);
        }
        return getAttack();
    }

    @Override
    public boolean tryDodge(int roll) {
        Talisman talisman = inventory.getActiveTalisman();
        return talisman != null && talisman.tryDodge(roll);
    }

    public void boostAttack(int amount) {
        if (amount <= 0 || amount > Integer.MAX_VALUE - getAttack()) {
            throw new GameRuleException("Недопустимый бонус к атаке");
        }
        attackBonus += amount;
    }

    public void resetAttackBonus() {
        attackBonus = 0;
    }

    public boolean useItem(int index, boolean inBattle) {
        return inventory.useItem(index, this, inBattle);
    }

    public void heal(int amount) {
        if (getHealth() == getMaxHealth()) {
            throw new GameRuleException("Здоровье уже полное");
        }
        restoreHealth(amount);
    }

    public void onVictory() {
        Talisman talisman = inventory.getActiveTalisman();
        if (talisman != null) {
            talisman.onVictory(this);
        }
    }

    public void addCoins(int amount) {
        if (amount <= 0) {
            throw new GameRuleException("Недопустимое количество монет");
        }
        coins = coins.plus(new Coins(amount));
    }

    public boolean canAfford(Coins price) {
        return coins.compareTo(price) >= 0;
    }

    public void spendCoins(Coins price) {
        if (!canAfford(price)) {
            throw new GameRuleException("Недостаточно монет");
        }
        coins = new Coins(getCoins() - price.getAmount());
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
}
