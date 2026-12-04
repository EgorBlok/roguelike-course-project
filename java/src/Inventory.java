public class Inventory {
    private static final int MAX_ITEMS = 5;
    private final String[] items = new String[MAX_ITEMS];
    private int itemsCount;
    private Talisman talisman;

    public Inventory() {
        this(0);
    }

    public Inventory(int initialItemsCount) {
        if (initialItemsCount < 0 || initialItemsCount > MAX_ITEMS) {
            throw new GameRuleException("Недопустимый размер инвентаря");
        }
        itemsCount = initialItemsCount;
        for (int i = 0; i < initialItemsCount; i++) {
            items[i] = "Начальный предмет";
        }
    }

    public Inventory(Inventory other) {
        this.itemsCount = other.itemsCount;
        for (int i = 0; i < itemsCount; i++) {
            this.items[i] = other.items[i];
        }
        if (other.talisman != null) {
            this.talisman = other.talisman.copy();
        }
    }

    public boolean addItem(String itemName) {
        if (itemName == null || itemName.isEmpty()) {
            throw new GameRuleException("Название предмета не может быть пустым");
        }
        if (itemsCount >= MAX_ITEMS) {
            throw new GameRuleException("Инвентарь заполнен (5 предметов)");
        }
        items[itemsCount] = itemName;
        itemsCount++;
        return true;
    }

    public boolean removeItem(String itemName) {
        for (int i = 0; i < itemsCount; i++) {
            if (items[i].equals(itemName)) {
                for (int j = i; j < itemsCount - 1; j++) {
                    items[j] = items[j + 1];
                }
                itemsCount--;
                items[itemsCount] = null;
                return true;
            }
        }
        throw new GameRuleException("Предмет отсутствует в инвентаре");
    }

    public boolean equipTalisman(Talisman talisman) {
        if (talisman == null) {
            throw new GameRuleException("Нельзя экипировать пустой талисман");
        }
        this.talisman = talisman;
        return true;
    }

    public int getItemsCount() {
        return itemsCount;
    }

    public String getTalisman() {
        return talisman == null ? "" : talisman.getName();
    }

    public Talisman getActiveTalisman() {
        return talisman;
    }

    public void showInfo() {
        System.out.println(toString());
    }

    @Override
    public String toString() {
        StringBuilder result = new StringBuilder("Предметы: " + itemsCount + "/" + MAX_ITEMS);
        for (int i = 0; i < itemsCount; i++) {
            result.append("\n").append(i + 1).append(". ").append(items[i]);
        }
        result.append("\nТалисман: ").append(talisman == null ? "отсутствует" : getTalisman());
        return result.toString();
    }
}
