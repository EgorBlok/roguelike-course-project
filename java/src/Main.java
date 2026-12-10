import java.util.Arrays;

public class Main {
    private static void showReward(Rewardable character) {
        System.out.println("Награда: " + character.getReward() + " монет");
    }

    private static void checkReward(BaseCharacter character) {
        System.out.print(character.getName() + ": ");
        if (character instanceof Rewardable rewardable) {
            showReward(rewardable);
        } else {
            System.out.println("Награда не предусмотрена");
        }
    }

    private static void tryAddItem(Inventory inventory, String name) {
        try {
            inventory.addItem(name);
            System.out.println("Добавлен предмет: " + name);
        } catch (GameRuleException error) {
            System.out.println("Отказ: " + error.getMessage());
        } finally {
            System.out.println("Попытка добавления завершена. Предметов: "
                    + inventory.getItemsCount());
        }
    }

    public static void main(String[] args) {
        Hero hero = new Hero("Рыцарь", 100, 20);
        Enemy enemy = new Enemy("Орк", 30, 8);
        Boss boss = new Boss("Страж подземелья", 60, 12);

        System.out.println("\n1. Интерфейс и наследование");
        showReward(enemy);
        showReward(boss);

        System.out.println("\n2. Раннее и позднее связывание");
        BaseCharacter character = boss;
        // Статические методы вызываются по имени класса.
        System.out.println("getKind через Boss: " + Boss.getKind());
        System.out.println("getKind через BaseCharacter: " + BaseCharacter.getKind());
        System.out.println("getRole через BaseCharacter: " + character.getRole());

        System.out.println("\n3. Проверка типа");
        checkReward(hero);
        checkReward(enemy);
        checkReward(boss);

        System.out.println("\n4. Динамическое конфигурирование");
        hero.equipTalisman(new BerserkerTalisman());
        System.out.println("Талисман: " + hero.getTalisman());
        System.out.println("Урон при проверке шанса 10: "
                + hero.getInventory().getActiveTalisman().modifyDamage(hero.getAttack(), 10));
        hero.equipTalisman(new HealerTalisman());
        System.out.println("Талисман: " + hero.getTalisman());
        System.out.println("Урон при проверке шанса 10: "
                + hero.getInventory().getActiveTalisman().modifyDamage(hero.getAttack(), 10));

        System.out.println("\n5. Глубокое копирование талисмана");
        Hero copy = new Hero(hero);
        copy.equipTalisman(new BerserkerTalisman());
        System.out.println("Оригинал: " + hero.getTalisman());
        System.out.println("Копия: " + copy.getTalisman());

        System.out.println("\n6. Исключения и finally");
        for (int i = 0; i < 4; i++) {
            hero.addItem("Зелье");
        }
        tryAddItem(hero.getInventory(), "Эликсир");
        tryAddItem(hero.getInventory(), "Шестой предмет");
        hero.removeItem("Зелье");
        System.out.println("После удаления: " + hero.getItemsCount());

        System.out.println("\n7. Стандартный интерфейс Comparable");
        Enemy[] enemies = { boss, enemy, new Enemy("Слизень", 15, 3) };
        Arrays.sort(enemies);
        for (Enemy current : enemies) {
            System.out.println(current.getName() + ": " + current.getMaxHealth() + " HP");
        }

        System.out.println("\n8. Пошаговый бой с обычным врагом и боссом");
        hero.takeDamage(40);
        Battle first = new Battle(hero, new Enemy("Скелет", 30, 8));
        while (!first.isFinished()) {
            first.playRound();
        }
        if (hero.isAlive()) {
            Battle finalBattle = new Battle(hero, new Boss("Страж", 60, 12));
            while (!finalBattle.isFinished()) {
                finalBattle.playRound();
            }
        }
        System.out.println("Итог: " + (hero.isAlive() ? "Победа" : "Поражение")
                + ", HP: " + hero.getHealth() + ", монеты: " + hero.getCoins());

        System.out.println("\n9. Повторное действие после окончания боя");
        try {
            first.playRound();
        } catch (GameRuleException error) {
            System.out.println("Отказ: " + error.getMessage());
        }
        System.out.println("Монеты не изменились: " + hero.getCoins());
    }
}
