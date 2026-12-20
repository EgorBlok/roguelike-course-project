public sealed interface RoomEvent
        permits RoomEvent.BattleEvent, RoomEvent.LootEvent, RoomEvent.ShopEvent, RoomEvent.EmptyEvent {
    record BattleEvent(Enemy enemy) implements RoomEvent {}
    record LootEvent(Item item) implements RoomEvent {}
    record ShopEvent(Shop shop) implements RoomEvent {}
    record EmptyEvent() implements RoomEvent {}
}
