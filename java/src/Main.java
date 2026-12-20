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

    private static void playBattle(Scanner input, Hero hero, Enemy enemy) {
        Battle battle = new Battle(hero, enemy);
        int turn = 1;
        while (battle.isActive()) {
            System.out.println("\n--------------- Ход " + turn + " ---------------");
            System.out.println(hero);
            System.out.println(enemy);
            System.out.println("\n[1] Атаковать   [2] Инвентарь   [0] Выход");

            int choice = readChoice(input, 2);
            if (choice == 0) {
                return;
            }
            if (choice == 2) {
                hero.getInventory().showInfo();
                continue;
            }

            battle.performTurn();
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
                playBattle(input, hero, enemies[choice - 1]);
            }
        } catch (GameRuleException e) {
            System.err.println("Ошибка игры: " + e.getMessage());
        }
    }
}
