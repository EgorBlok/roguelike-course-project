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

    // Стартовое снаряжение для проверки предметов до появления комнат.
    private static void prepareInventory(Scanner input, Inventory inventory) {
        inventory.addItem(new HealingPotion());
        inventory.addItem(new HealingPotion());
        inventory.addItem(new AttackPotion());
        inventory.equipTalisman(new HealerTalisman());

        System.out.println("\nСтартовое снаряжение");
        inventory.showInfo();

        Talisman[] options = {new BerserkerTalisman(), new AgilityTalisman()};
        System.out.println("\nВыберите талисман на замену");
        for (int i = 0; i < options.length; i++) {
            System.out.println("[" + (i + 1) + "] " + options[i].describe());
        }
        System.out.println("[0] Оставить текущий талисман");
        int choice = readChoice(input, options.length);
        if (choice == 0) {
            return;
        }

        Talisman selected = options[choice - 1];
        System.out.println("Заменить \"" + inventory.getActiveTalisman().getName()
                + "\" на \"" + selected.getName() + "\"? [1] Да  [0] Нет");
        if (readChoice(input, 1) == 1) {
            inventory.equipTalisman(selected, true);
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

    private static void playBattle(Scanner input, Hero hero, Enemy enemy) {
        Battle battle = new Battle(hero, enemy);
        Talisman talisman = hero.getInventory().getActiveTalisman();
        if (talisman != null) {
            System.out.println("\nТалисман: " + talisman.describe());
        }

        int turn = 1;
        while (battle.isActive()) {
            System.out.println("\n--------------- Ход " + turn + " ---------------");
            System.out.println(hero);
            System.out.println(enemy);
            System.out.println("\n[1] Атаковать   [2] Инвентарь и зелья   [0] Выход");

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

    public static void main(String[] args) {
        try (Scanner input = new Scanner(System.in)) {
            // До появления комнат игрок выбирает противника для одного боя.
            Hero hero = new Hero("Рыцарь", 100, 15);
            Enemy[] enemies = {
                new Enemy("Гоблин", 35, 7),
                new Enemy("Скелет", 50, 10, new EnemyAbility(EnemyAbility.Type.DODGE, 20)),
                new Boss("Дракон", 100, 14)
            };

            System.out.println("========== ПОДЗЕМЕЛЬЕ ==========");
            System.out.println(hero);
            System.out.println("\nВыберите противника");
            for (int i = 0; i < enemies.length; i++) {
                System.out.println("[" + (i + 1) + "] " + enemies[i]);
            }
            System.out.println("[0] Выход");

            int choice = readChoice(input, enemies.length);
            if (choice != 0) {
                prepareInventory(input, hero.getInventory());
                playBattle(input, hero, enemies[choice - 1]);
            }
        } catch (GameRuleException e) {
            System.err.println("Ошибка игры: " + e.getMessage());
        }
    }
}
