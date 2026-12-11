import java.util.Collections;
import java.util.LinkedList;
import java.util.List;
import java.util.TreeMap;
import java.util.function.Function;

public class Shop {
    private final TreeMap<String, Coins> prices = new TreeMap<>();
    private final LinkedList<String> offers = new LinkedList<>();
    private Function<Coins, Coins> priceRule = price -> price;

    public void addOffer(String name, Coins price) {
        if (name == null || name.isEmpty()) {
            throw new GameRuleException("Название предложения не может быть пустым");
        }
        if (price == null) {
            throw new GameRuleException("Цена товара не задана");
        }
        Coins oldPrice = prices.get(name);
        if (oldPrice != null && !oldPrice.equals(price)) {
            throw new GameRuleException("Для товара уже задана другая цена");
        }
        prices.putIfAbsent(name, price);
        offers.add(name);
    }

    public boolean removeOffer(String name) {
        return offers.remove(name);
    }

    public Coins getPrice(String name) {
        Coins price = prices.get(name);
        if (price == null) {
            throw new GameRuleException("Цена товара не найдена");
        }
        return priceRule.apply(price);
    }

    public boolean hasAffordableOffer(Coins budget) {
        return offers.stream().anyMatch(name -> this.getPrice(name).compareTo(budget) <= 0);
    }

    public void setPriceRule(Function<Coins, Coins> rule) {
        if (rule == null) {
            throw new GameRuleException("Правило расчёта цены не задано");
        }
        priceRule = rule;
    }

    public List<String> getOffers() {
        return Collections.unmodifiableList(offers);
    }

    public void showPrices() {
        prices.forEach((name, price) -> System.out.println(name + ": " + this.getPrice(name)));
    }
}
