import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

public final class Shop {
    private final List<ShopOffer> offers = new ArrayList<>();

    public static Shop createDefault() {
        Shop shop = new Shop();
        shop.addOffer(new HealingPotion(), new Coins(5));
        shop.addOffer(new HealingPotion(), new Coins(5));
        shop.addOffer(new AttackPotion(), new Coins(10));
        shop.addOffer(new HealerTalisman(), new Coins(15));
        shop.addOffer(new BerserkerTalisman(), new Coins(15));
        shop.addOffer(new AgilityTalisman(), new Coins(15));
        return shop;
    }

    public void addOffer(Item item, Coins price) {
        offers.add(new ShopOffer(item, price));
    }

    public List<ShopOffer> getOffers() {
        return Collections.unmodifiableList(offers);
    }

    public boolean buy(int index, Hero hero, boolean replace) {
        if (index < 0 || index >= offers.size()) {
            return false;
        }
        ShopOffer offer = offers.get(index);
        if (!offer.canPurchase(hero, replace)) {
            return false;
        }

        if (!hero.getInventory().acceptItem(offer.item(), replace)) {
            return false;
        }
        hero.spendCoins(offer.price());
        offers.remove(index);
        return true;
    }
}
