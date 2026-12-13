public sealed interface RoomEvent
        permits RoomEvent.BattleEvent, RoomEvent.LootEvent, RoomEvent.ShopEvent {
    record BattleEvent(String enemyName) implements RoomEvent {}
    record LootEvent(String itemName) implements RoomEvent {}
    record ShopEvent(int itemCount) implements RoomEvent {}

    static String describe(RoomEvent event) {
        return switch (event) {
            case BattleEvent battle -> "Бой: " + battle.enemyName();
            case LootEvent loot -> "Находка: " + loot.itemName();
            case ShopEvent shop -> "Магазин: предложений " + shop.itemCount();
        };
    }
}
