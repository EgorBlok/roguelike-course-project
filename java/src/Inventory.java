import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.stream.Collectors;
import java.util.stream.IntStream;

public class Inventory {
    private static final int MAX_ITEMS = 5;
    private final List<String> items;
    private Talisman talisman;

    public Inventory() {
        this(0);
    }

    public Inventory(int initialItemsCount) {
        if (initialItemsCount < 0 || initialItemsCount > MAX_ITEMS) {
            throw new GameRuleException("Недопустимый размер инвентаря");
        }
        items = new ArrayList<>(Collections.nCopies(initialItemsCount, "Начальный предмет"));
    }

    public Inventory(Inventory other) {
        items = new ArrayList<>(other.items);
        if (other.talisman != null) {
            talisman = other.talisman.copy();
        }
    }

    public boolean addItem(String itemName) {
        if (itemName == null || itemName.isEmpty()) {
            throw new GameRuleException("Название предмета не может быть пустым");
        }
        if (items.size() >= MAX_ITEMS) {
            throw new GameRuleException("Инвентарь заполнен (5 предметов)");
        }
        return items.add(itemName);
    }

    public boolean removeItem(String itemName) {
        if (!items.remove(itemName)) {
            throw new GameRuleException("Предмет отсутствует в инвентаре");
        }
        return true;
    }

    public boolean equipTalisman(Talisman talisman) {
        if (talisman == null) {
            throw new GameRuleException("Нельзя экипировать пустой талисман");
        }
        this.talisman = talisman;
        return true;
    }

    public int getItemsCount() {
        return items.size();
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
        String itemLines = IntStream.range(0, items.size())
                .mapToObj(i -> "\n" + (i + 1) + ". " + items.get(i))
                .collect(Collectors.joining());
        return "Предметы: " + items.size() + "/" + MAX_ITEMS + itemLines
                + "\nТалисман: " + (talisman == null ? "отсутствует" : getTalisman());
    }
}
