public record ShopOffer(Item item, Coins price) {
    public ShopOffer {
        if (item == null || price == null || price.getAmount() == 0) {
            throw new GameRuleException("Для продажи нужны предмет и положительная цена");
        }
    }

    public boolean canPurchase(Hero hero, boolean replace) {
        return hero.isAlive() && hero.canAfford(price)
                && hero.getInventory().canAccept(item, replace);
    }
}
