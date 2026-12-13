import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collection;
import java.util.List;
import java.util.function.Predicate;
import java.util.stream.Stream;

public class Main {
    private static void printNumbers(List<Integer> values) {
        values.forEach(value -> System.out.print(value + " "));
        System.out.println();
    }

    // Аналог обобщённой лямбды C++: обобщённый метод.
    private static <T> void printAll(Collection<T> values) {
        values.forEach(value -> System.out.print(value + "; "));
        System.out.println();
    }

    public static void main(String[] args) {
        // 1. ArrayList и полиморфизм.
        System.out.println("\n1. Контейнер персонажей");
        CharacterCatalog<BaseCharacter> characters = new CharacterCatalog<>();
        characters.add(new Hero("Рыцарь", 100, 20));
        characters.add(new Enemy("Орк", 30, 8));
        Enemy skeleton = new Enemy("Скелет", 40, 6);
        skeleton.takeDamage(40);
        characters.add(skeleton);
        characters.add(new Boss("Дракон", 100, 25));
        characters.getCharacters().forEach(character ->
                System.out.println(character.getRole() + ": " + character));

        // 2. Массив, LinkedList, TreeMap и обобщённый метод.
        System.out.println("\n2. Цены и предложения магазина");
        Integer[] basePrices = {10, 15, 20};
        Shop shop = new Shop();
        shop.addOffer("Зелье лечения", new Coins(basePrices[0]));
        shop.addOffer("Зелье атаки", new Coins(basePrices[1]));
        shop.addOffer("Берсерк", new Coins(basePrices[2]));
        shop.showPrices();
        System.out.print("Цены (массив): ");
        printAll(Arrays.asList(basePrices));
        System.out.print("Предложения (LinkedList): ");
        printAll(shop.getOffers());
        shop.removeOffer("Зелье атаки");
        System.out.print("После снятия предложения: ");
        printAll(shop.getOffers());

        // 3. min, max, filter/findFirst и sort.
        System.out.println("\n3. Поиск и сортировка");
        BaseCharacter weakest = characters.findWeakest();
        if (weakest != null) {
            System.out.println("Минимальная атака: " + weakest.getName()
                    + " (" + weakest.getAttack() + ")");
        }
        BaseCharacter strongest = characters.findStrongest();
        if (strongest != null) {
            System.out.println("Максимальная атака: " + strongest.getName()
                    + " (" + strongest.getAttack() + ")");
        }
        BaseCharacter found = characters.find("Орк");
        if (found != null) {
            System.out.println("Найден: " + found);
            System.out.println("По ID найден тот же объект: "
                    + (characters.find(found.getId()) == found));
        }
        System.out.println("Гоблин не найден: " + (characters.find("Гоблин") == null));
        characters.sortByAttack();
        characters.getCharacters().forEach(character ->
                System.out.println(character.getName() + ": " + character.getAttack()));

        // 4. map, contains, copy, filter, remove и subList.
        System.out.println("\n4. Работа с характеристиками");
        List<Integer> attacks = characters.getAttacks();
        System.out.print("Атаки (List): ");
        printNumbers(attacks);
        System.out.print("Базовые цены (массив): ");
        printNumbers(Arrays.asList(basePrices));
        System.out.print("Первые две атаки (subList): ");
        printNumbers(attacks.subList(0, 2));
        System.out.println("Атака 20 существует: " + attacks.contains(20));
        List<Integer> archive = new ArrayList<>(attacks);
        System.out.print("Копия атак: ");
        printAll(archive);
        List<Integer> strongAttacks = attacks.stream()
                .filter(attack -> attack > 10).toList();
        System.out.print("Атаки больше 10: ");
        printAll(strongAttacks);
        archive.remove(Integer.valueOf(6));
        System.out.print("Архив после удаления атаки 6: ");
        printAll(archive);

        // 5. Ленивые операции Stream API. removeIf.
        System.out.println("\n5. Представления и удаление");
        Stream<String> livingNames = characters.getCharacters().stream()
                .filter(character -> character.isAlive())
                .map(character -> character.getName());
        System.out.print("Живые персонажи: ");
        livingNames.forEachOrdered(name -> System.out.print(name + "; "));
        System.out.println();
        System.out.println("Удалено побеждённых: " + characters.removeDefeated());
        System.out.println("Осталось персонажей: " + characters.size());

        // 6. Захват effectively final и anyMatch.
        System.out.println("\n6. Захват переменных");
        int limit = 10;
        Predicate<Integer> check = attack -> attack > limit;
        // limit = 30; // Ошибка: limit перестанет быть effectively final.
        int newLimit = 30;
        Predicate<Integer> newCheck = attack -> attack > newLimit;
        System.out.println("Первый порог: " + limit);
        System.out.println("Захват порога 10: " + attacks.stream().anyMatch(check));
        System.out.println("Новая лямбда (порог 30): " + attacks.stream().anyMatch(newCheck));

        // 7. Function и замена правила цены.
        System.out.println("\n7. Правило цены магазина");
        Coins budget = new Coins(8);
        System.out.println("Обычная цена зелья: " + shop.getPrice("Зелье лечения"));
        System.out.println("Доступны товары за " + budget + ": " + shop.hasAffordableOffer(budget));
        shop.setPriceRule(price -> new Coins(price.getAmount() / 2));
        System.out.println("Цена со скидкой 50% (округление вниз): " + shop.getPrice("Зелье лечения"));
        System.out.println("Доступны товары за " + budget + ": " + shop.hasAffordableOffer(budget));

        // 8. sealed interface, record, switch.
        System.out.println("\n8. События комнат");
        List<RoomEvent> rooms = List.of(
                new RoomEvent.BattleEvent("Орк"),
                new RoomEvent.LootEvent("Зелье лечения"),
                new RoomEvent.ShopEvent(shop.getOffers().size()),
                new RoomEvent.BattleEvent("Дракон"));
        rooms.forEach(room -> System.out.println(RoomEvent.describe(room)));

        // 9. Удаление одного предмета из инвентаря.
        System.out.println("\n9. Инвентарь");
        Inventory inventory = new Inventory();
        inventory.addItem("Зелье лечения");
        inventory.addItem("Зелье атаки");
        inventory.addItem("Зелье лечения");
        inventory.removeItem("Зелье лечения");
        inventory.showInfo();
    }
}
