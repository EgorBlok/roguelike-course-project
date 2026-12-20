import java.util.List;
import java.util.Scanner;

public class Main {
    private static int readChoice(Scanner input, int maxChoice) {
        while (true) {
            System.out.print("Ваш выбор: ");
            if (!input.hasNextLine()) {
                return 0;
            }

            try {
                int choice = Integer.parseInt(input.nextLine().trim());
                if (choice >= 0 && choice <= maxChoice) {
                    return choice;
                }
            } catch (NumberFormatException e) {
            }
            System.out.println("Введите число от 0 до " + maxChoice + ".");
        }
    }

    private static boolean choosePotion(Scanner input, Battle battle, Inventory inventory) {
        inventory.showInfo();
        if (inventory.getItemsCount() == 0) {
            System.out.println("Зелья закончились.");
            return false;
        }
        System.out.println("Выберите зелье. Его применение занимает ход.\n[0] Назад");
        int choice = readChoice(input, inventory.getItemsCount());
        if (choice == 0) {
            return false;
        }
        if (!battle.useItem(choice - 1)) {
            System.out.println("Здоровье уже полное. Зелье и ход сохранены.");
            return false;
        }
        return true;
    }

    private static void playBattle(Scanner input, Hero hero, Room room) {
        Battle battle = room.createBattle(hero);
        if (battle == null) {
            System.out.println("Комната уже пройдена.");
            return;
        }
        Enemy enemy = room.getEnemy();
        Talisman talisman = hero.getInventory().getActiveTalisman();
        if (talisman != null) {
            System.out.println("\nТалисман: " + talisman.describe());
        }

        int turn = 1;
        while (battle.isActive()) {
            System.out.println("\n--------------- Ход " + turn + " ---------------");
            System.out.println(hero);
            System.out.println(enemy);
            System.out.println("\n[1] Атаковать   [2] Инвентарь и зелья   [0] Завершить игру");

            int choice = readChoice(input, 2);
            if (choice == 0) {
                battle.cancel();
                return;
            }
            if (choice == 1) {
                battle.performTurn();
            } else if (!choosePotion(input, battle, hero.getInventory())) {
                continue;
            }
            turn++;
        }
        System.out.println("\nИтоги боя");
        System.out.println(hero);
        System.out.println(enemy);
    }

    private static boolean confirmReplacement(Scanner input, Inventory inventory, Item item) {
        Talisman current = inventory.getActiveTalisman();
        if (!(item instanceof Talisman) || current == null) {
            return false;
        }
        System.out.println("Заменить \"" + current.getName() + "\" на \"" + item.getName()
                + "\"? [1] Да  [0] Нет");
        return readChoice(input, 1) == 1;
    }

    private static void visitLootRoom(Scanner input, Hero hero, Room room) {
        Item item = room.getLoot();
        if (item == null) {
            System.out.println("Здесь больше нет предметов.");
            return;
        }
        System.out.println("\nНаходка: " + item.describe());
        System.out.println("[1] Подобрать   [0] Оставить");
        if (readChoice(input, 1) == 0) {
            return;
        }

        boolean replace = confirmReplacement(input, hero.getInventory(), item);
        if (room.pickUpItem(hero, replace)) {
            System.out.println("Предмет получен.");
            hero.getInventory().showInfo();
        } else if (item instanceof Consumable) {
            System.out.println("В инвентаре нет места для зелья.");
        }
    }

    private static void visitShop(Scanner input, Hero hero, Room room) {
        List<ShopOffer> offers = room.getShop().getOffers();
        while (!offers.isEmpty()) {
            System.out.println("\n========== МАГАЗИН ==========");
            System.out.println("Монеты: " + hero.getCoins());
            for (int i = 0; i < offers.size(); i++) {
                ShopOffer offer = offers.get(i);
                System.out.println("[" + (i + 1) + "] " + offer.price() + " | " + offer.item().describe());
            }
            System.out.println("[0] Покинуть магазин");
            int choice = readChoice(input, offers.size());
            if (choice == 0) {
                return;
            }

            ShopOffer offer = offers.get(choice - 1);
            if (!hero.canAfford(offer.price())) {
                System.out.println("Недостаточно монет.");
                continue;
            }

            boolean replace = confirmReplacement(input, hero.getInventory(), offer.item());
            if (room.buyItem(choice - 1, hero, replace)) {
                System.out.println("Покупка совершена. Осталось монет: " + hero.getCoins());
            } else if (offer.item() instanceof Consumable) {
                System.out.println("В инвентаре нет места для зелья.");
            }
        }
        System.out.println("Все товары распроданы.");
    }

    // До появления GameRun комнаты можно проверять в любом порядке.
    private static void exploreRooms(Scanner input) {
        Hero hero = new Hero("Рыцарь", 100, 15);
        hero.addCoins(20);
        hero.getInventory().addItem(new HealingPotion());
        hero.getInventory().addItem(new AttackPotion());

        Room[] rooms = {
            new Room(new Enemy("Гоблин", 35, 7)),
            new Room(new Enemy("Скелет", 50, 10, new EnemyAbility(EnemyAbility.Type.DODGE, 20))),
            new Room(new Boss("Дракон", 100, 14)),
            Room.createRandomLootRoom(),
            new Room(Shop.createDefault())
        };

        int inventoryChoice = rooms.length + 1;
        while (hero.isAlive()) {
            System.out.println("\n========== ПОДЗЕМЕЛЬЕ ==========");
            System.out.println(hero);
            System.out.println("\nВыберите комнату");
            for (int i = 0; i < rooms.length; i++) {
                System.out.println("[" + (i + 1) + "] " + rooms[i].describe());
            }
            System.out.println("[" + inventoryChoice + "] Инвентарь   [0] Выход");

            int choice = readChoice(input, inventoryChoice);
            if (choice == 0) {
                return;
            }
            if (choice == inventoryChoice) {
                hero.getInventory().showInfo();
                continue;
            }

            Room room = rooms[choice - 1];
            if (room.isCombat()) {
                playBattle(input, hero, room);
                if (!room.canLeave()) {
                    return;
                }
            } else if (room.getShop() != null) {
                visitShop(input, hero, room);
            } else {
                visitLootRoom(input, hero, room);
            }
        }
    }

    public static void main(String[] args) {
        try (Scanner input = new Scanner(System.in)) {
            exploreRooms(input);
        } catch (GameRuleException e) {
            System.err.println("Ошибка игры: " + e.getMessage());
        }
    }
}
