import java.util.Random;

public final class Room {
    private static final Random RANDOM = new Random();
    private RoomEvent event;

    public Room(Enemy enemy) {
        if (enemy == null) {
            throw new GameRuleException("В боевой комнате нужен противник");
        }
        event = new RoomEvent.BattleEvent(enemy);
    }

    public Room(Item item) {
        if (item == null) {
            throw new GameRuleException("В комнате с находкой нужен предмет");
        }
        event = new RoomEvent.LootEvent(item);
    }

    public Room(Shop shop) {
        if (shop == null) {
            throw new GameRuleException("В торговой комнате нужен магазин");
        }
        event = new RoomEvent.ShopEvent(shop);
    }

    public static Room createRandomLootRoom() {
        Item item = switch (RANDOM.nextInt(5)) {
            case 0 -> new HealingPotion();
            case 1 -> new AttackPotion();
            case 2 -> new HealerTalisman();
            case 3 -> new BerserkerTalisman();
            default -> new AgilityTalisman();
        };
        return new Room(item);
    }

    public boolean isCombat() {
        return event instanceof RoomEvent.BattleEvent;
    }

    public boolean isBoss() {
        return getEnemy() instanceof Boss;
    }

    public boolean canLeave() {
        return !isCombat() || !getEnemy().isAlive();
    }

    public Enemy getEnemy() {
        return event instanceof RoomEvent.BattleEvent battle ? battle.enemy() : null;
    }

    public Item getLoot() {
        return event instanceof RoomEvent.LootEvent loot ? loot.item() : null;
    }

    public Shop getShop() {
        return event instanceof RoomEvent.ShopEvent trade ? trade.shop() : null;
    }

    public Battle createBattle(Hero hero) {
        if (!hero.isAlive() || canLeave()) {
            return null;
        }
        return new Battle(hero, getEnemy());
    }

    public boolean pickUpItem(Hero hero, boolean replace) {
        Item item = getLoot();
        if (item == null || !hero.isAlive() || !hero.getInventory().acceptItem(item, replace)) {
            return false;
        }
        event = new RoomEvent.EmptyEvent();
        return true;
    }

    public boolean buyItem(int index, Hero hero, boolean replace) {
        Shop shop = getShop();
        return shop != null && shop.buy(index, hero, replace);
    }

    public String getTitle() {
        return switch (event) {
            case RoomEvent.BattleEvent battle when !battle.enemy().isAlive() -> "КОМНАТА ПРОЙДЕНА";
            case RoomEvent.BattleEvent battle -> isBoss() ? "БОСС" : "БОЙ";
            case RoomEvent.LootEvent loot -> "НАХОДКА";
            case RoomEvent.ShopEvent trade -> "МАГАЗИН";
            case RoomEvent.EmptyEvent empty -> "КОМНАТА ПРОЙДЕНА";
        };
    }
}
