public class Main {
    public static void main(String[] args) {
        Hero hero = new Hero("Рыцарь", 100, 20);
        Enemy enemy = new Enemy("Орк", 30, 8);
        Boss boss = new Boss("Страж", 60, 12);

        // 1. Перегрузка методов.
        System.out.println("\n1. Перегрузка методов");

        CharacterCatalog<Enemy> enemies =
                new CharacterCatalog<>();

        Enemy orc = new Enemy("Орк", 30, 8);
        int orcId = orc.getId();

        enemies.add(orc);

        Enemy byName = enemies.find("Орк");
        Enemy byId = enemies.find(orcId);

        if (byName != null && byId != null) {
            System.out.println("По имени: " + byName);
            System.out.println("По ID: " + byId);

            System.out.println("Один объект: "
                    + (byName == byId));
        }

        System.out.println("Несуществующий персонаж: "
                + (enemies.find("Гоблин") == null));

        // 2. Аналоги перегруженных операторов.
        System.out.println("\n2. Аналоги операторов");

        Coins reward = new Coins(10);
        Coins bonus = new Coins(5);

        Coins total = reward.plus(bonus);

        System.out.println(reward + " + " + bonus
                + " = " + total);

        total = total.plus(new Coins(20));

        System.out.println("После добавления 20: "
                + total);

        System.out.println("reward.equals(bonus): "
                + reward.equals(bonus));

        System.out.println("reward.equals(Coins(10)): "
                + reward.equals(new Coins(10)));

        System.out.println("reward > bonus: "
                + (reward.compareTo(bonus) > 0));

        System.out.println("reward < total: "
                + (reward.compareTo(total) < 0));

        hero.addCoins(10);
        hero.addCoins(5);

        System.out.println("Монеты героя: "
                + hero.getCoins());

        // 3. Package-private и вывод иерархии.
        System.out.println("\n3. Вывод объектов");

        System.out.println("Package-private getAmount(): "
                + total.getAmount());

        System.out.println("Метод toString(): " + total);

        BaseCharacter heroRef = hero;
        BaseCharacter enemyRef = enemy;
        BaseCharacter bossRef = boss;

        System.out.println(heroRef);
        System.out.println(enemyRef);
        System.out.println(bossRef);

        // 4. Обобщённый метод.
        System.out.println("\n4. Обобщённый метод");

        hero.takeDamage(35);

        System.out.println("Здоровье героя: "
                + NumericUtils.percent(
                        hero.getHealth(),
                        hero.getMaxHealth())
                + "%");

        System.out.println("Дробные числа: "
                + NumericUtils.percent(2.5, 10.0)
                + "%");

        // Недопустимый тип:
        // NumericUtils.percent("65", "100");

        // 5. Обобщённый класс.
        System.out.println("\n5. Обобщённый класс");

        CharacterCatalog<Boss> bosses =
                new CharacterCatalog<>();

        bosses.add(new Boss("Страж", 60, 12));
        bosses.add(new Boss("Дракон", 100, 25));

        System.out.println("До переноса:");
        System.out.println("Противников: "
                + enemies.size());
        System.out.println("Боссов: "
                + bosses.size());

        enemies.takeAll(bosses);

        System.out.println("После переноса:");
        System.out.println("Противников: "
                + enemies.size());
        System.out.println("Боссов: "
                + bosses.size());

        Enemy dragon = enemies.find("Дракон");

        if (dragon != null) {
            System.out.println("Найден: " + dragon);
        }

        // Недопустимые операции:
        // CharacterCatalog<Integer> numbers;
        // bosses.takeAll(enemies);
    }
}