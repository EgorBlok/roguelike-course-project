import java.util.ArrayList;
import java.util.List;

public final class Inventory {
    private static final int MAX_ITEMS = 5;
    private final List<Consumable> items = new ArrayList<>();
    private Talisman talisman;

    public Inventory() {
    }

    public Inventory(Inventory other) {
        for (Consumable item : other.items) {
            items.add(item.copy());
        }
        if (other.talisman != null) {
            talisman = other.talisman.copy();
        }
    }

    public boolean hasSpace() {
        return items.size() < MAX_ITEMS;
    }

    public boolean canAccept(Item item, boolean replace) {
        if (item instanceof Talisman) {
            return talisman == null || replace;
        }
        return item instanceof Consumable && hasSpace();
    }

    public boolean acceptItem(Item item, boolean replace) {
        if (item instanceof Talisman newTalisman) {
            return equipTalisman(newTalisman, replace);
        }
        if (item instanceof Consumable potion) {
            return addItem(potion);
        }
        return false;
    }

    public boolean addItem(Consumable item) {
        if (item == null || !hasSpace()) {
            return false;
        }
        return items.add(item);
    }

    public boolean useItem(int index, Hero hero, boolean inBattle) {
        if (index < 0 || index >= items.size()) {
            return false;
        }
        if (!items.get(index).apply(hero, inBattle)) {
            return false;
        }
        items.remove(index);
        return true;
    }

    public boolean equipTalisman(Talisman newTalisman) {
        return equipTalisman(newTalisman, false);
    }

    public boolean equipTalisman(Talisman newTalisman, boolean replace) {
        if (newTalisman == null || (talisman != null && !replace)) {
            return false;
        }
        talisman = newTalisman;
        return true;
    }

    public int getItemsCount() {
        return items.size();
    }

    public Talisman getActiveTalisman() {
        return talisman;
    }

    public void showInfo() {
        System.out.println("Предметы: " + items.size() + "/" + MAX_ITEMS);
        for (int i = 0; i < items.size(); i++) {
            System.out.println("[" + (i + 1) + "] " + items.get(i).describe());
        }
        System.out.println("Талисман: " + (talisman == null ? "отсутствует" : talisman.describe()));
    }
}
