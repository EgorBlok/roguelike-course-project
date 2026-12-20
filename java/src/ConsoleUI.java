import java.util.List;
import java.util.Scanner;

public final class ConsoleUI {
    private static final String LINE = "-".repeat(60);
    private static final int BAR_WIDTH = 20;
    private final Scanner input;

    public ConsoleUI(Scanner input) {
        this.input = input;
    }

    private void showTitle(String title, ConsoleColor color) {
        System.out.println();
        System.out.println(color.paint(LINE + "\n  " + title + "\n" + LINE));
    }

    private void showHealth(BaseCharacter character) {
        double percent = NumericUtils.percent(character.getHealth(), character.getMaxHealth());
        int filled = (int) (percent * BAR_WIDTH / 100);
        if (character.isAlive() && filled == 0) {
            filled = 1;
        }

        ConsoleColor color = ConsoleColor.GREEN;
        if (percent <= 25) {
            color = ConsoleColor.RED;
        } else if (percent <= 50) {
            color = ConsoleColor.YELLOW;
        }

        String bar = color.paint("#".repeat(filled)) + "-".repeat(BAR_WIDTH - filled);
        System.out.println("[" + bar + "]  HP: " + character.getHealth() + "/" + character.getMaxHealth()
                + "  |  Атака: " + character.getAttack());
    }

    private void showHero(Hero hero) {
        System.out.println(hero + "  |  " + ConsoleColor.YELLOW.paint("Монеты: " + hero.getCoins()));
        showHealth(hero);
        Talisman talisman = hero.getInventory().getActiveTalisman();
        if (talisman != null) {
            System.out.println(ConsoleColor.CYAN.paint("Талисман: " + talisman.describe()));
        }
    }

    private int readChoice(int maxChoice) {
        while (true) {
            System.out.print("Ваш выбор: ");
            if (!input.hasNextLine()) {
                return 0;
            }

            int choice;
            try {
                choice = Integer.parseInt(input.nextLine().trim());
            } catch (NumberFormatException e) {
                choice = -1;
            }
            if (choice >= 0 && choice <= maxChoice) {
                return choice;
            }
            System.out.println(ConsoleColor.RED.paint("Введите число от 0 до " + maxChoice + "."));
        }
    }

    public void run() {
        while (true) {
            showTitle("П О Д З Е М Е Л Ь Е", ConsoleColor.CYAN);
            System.out.println("  [1] Начать игру\n  [2] Правила игры\n  [0] Выход");
            System.out.println(LINE);
            int choice = readChoice(2);
            if (choice == 0) {
                return;
            }
            if (choice == 2) {
                showRules();
                continue;
            }

            boolean playAgain = true;
            while (playAgain) {
                playAgain = playRun();
            }
        }
    }

    private void showRules() {
        showTitle("ПРАВИЛА ИГРЫ", ConsoleColor.CYAN);
        System.out.println("Пройдите семь комнат и победите дракона. Вернуться назад нельзя.");
        System.out.println("Герой ходит первым. После атаки или зелья выживший враг отвечает.");
        System.out.println("Просмотр инвентаря не тратит ход. Лечиться можно и между боями.");
        System.out.println("Зелье силы действует до конца боя.");
        System.out.println("В инвентаре есть место для пяти зелий и одного талисмана.");
        System.out.println("Талисман действует автоматически. При замене старый исчезает.");
        System.out.println("Монеты за победы можно потратить в магазине в четвёртой комнате.");
        System.out.println("Если герой погибнет, придётся начать заново.");
    }

    private boolean playRun() {
        GameRun game = new GameRun();
        while (game.isActive()) {
            int choice = chooseAction(game);
            if (choice == 0) {
                game.cancel();
                return false;
            }
            if (choice == 2) {
                openInventory(game);
            } else if (choice == 3) {
                game.advance();
            } else if (game.inBattle()) {
                game.performTurn();
            } else if (game.getCurrentRoom().getLoot() != null) {
                pickUpItem(game);
            } else if (game.getCurrentRoom().getShop() != null) {
                visitShop(game);
            } else {
                game.advance();
            }
        }

        if (game.getState() == GameRun.State.VICTORY) {
            showTitle("ПОДЗЕМЕЛЬЕ ПРОЙДЕНО! Дракон побеждён.", ConsoleColor.GREEN);
        } else {
            showTitle("ПОХОД ОКОНЧЕН. Герой погиб в комнате " + game.getRoomNumber() + ".", ConsoleColor.RED);
        }
        showHero(game.getHero());
        System.out.println("\n[1] Сыграть ещё раз   [0] В главное меню");
        return readChoice(1) == 1;
    }

    private int chooseAction(GameRun game) {
        Room room = game.getCurrentRoom();
        String title = "КОМНАТА " + game.getRoomNumber() + " / " + game.getRoomCount()
                + "  |  " + room.getTitle();
        if (game.inBattle()) {
            title += "  |  Ход " + game.getTurn();
        }
        showTitle(title, ConsoleColor.CYAN);
        showHero(game.getHero());

        if (game.inBattle()) {
            Enemy enemy = room.getEnemy();
            System.out.println("\n" + ConsoleColor.RED.paint(enemy.describe()));
            showHealth(enemy);
        } else if (room.getLoot() != null) {
            System.out.println("\n" + ConsoleColor.CYAN.paint("Находка: " + room.getLoot().describe()));
        }

        System.out.println(LINE);
        if (game.inBattle()) {
            System.out.println("[1] Атаковать");
        } else if (room.getLoot() != null) {
            System.out.println("[1] Подобрать");
        } else if (room.getShop() != null) {
            System.out.println("[1] Войти в магазин");
        } else {
            System.out.println("[1] Следующая комната");
        }
        System.out.println("[2] Инвентарь и зелья");
        boolean canSkip = room.getLoot() != null || room.getShop() != null;
        if (canSkip) {
            System.out.println("[3] Следующая комната");
        }
        System.out.println("[0] Завершить поход и вернуться в меню");
        return readChoice(canSkip ? 3 : 2);
    }

    private void openInventory(GameRun game) {
        showTitle("ИНВЕНТАРЬ", ConsoleColor.CYAN);
        Hero hero = game.getHero();
        Inventory inventory = hero.getInventory();
        inventory.showInfo();
        if (inventory.getItemsCount() == 0) {
            System.out.println("Зелья закончились.");
            return;
        }

        boolean inBattle = game.inBattle();
        if (inBattle) {
            System.out.println("Применение зелья занимает ход.");
        } else {
            System.out.println("Вне боя можно использовать только зелье лечения.");
        }
        System.out.println("Выберите зелье или [0] Назад");
        int choice = readChoice(inventory.getItemsCount());
        if (choice == 0) {
            return;
        }

        int oldHealth = hero.getHealth();
        if (!game.useItem(choice - 1)) {
            System.out.println("Сейчас это зелье применить нельзя. Оно осталось в инвентаре.");
        } else if (!inBattle) {
            System.out.println(ConsoleColor.GREEN.paint("Восстановлено " + (hero.getHealth() - oldHealth) + " HP."));
        }
    }

    private boolean confirmReplacement(Inventory inventory, Item item) {
        Talisman current = inventory.getActiveTalisman();
        if (!(item instanceof Talisman) || current == null) {
            return false;
        }
        System.out.println("Заменить \"" + current.getName() + "\" на \"" + item.getName()
                + "\"? [1] Да  [0] Нет");
        return readChoice(1) == 1;
    }

    private void pickUpItem(GameRun game) {
        Inventory inventory = game.getHero().getInventory();
        Item item = game.getCurrentRoom().getLoot();
        boolean replace = confirmReplacement(inventory, item);
        if (game.pickUpItem(replace)) {
            System.out.println("Предмет получен.");
            inventory.showInfo();
        } else if (item instanceof Consumable) {
            System.out.println(ConsoleColor.RED.paint("В инвентаре нет места для зелья."));
        }
    }

    private void visitShop(GameRun game) {
        Hero hero = game.getHero();
        List<ShopOffer> offers = game.getCurrentRoom().getShop().getOffers();
        while (!offers.isEmpty()) {
            showTitle("МАГАЗИН", ConsoleColor.CYAN);
            System.out.println(ConsoleColor.YELLOW.paint("Монеты: " + hero.getCoins()));
            for (int i = 0; i < offers.size(); i++) {
                ShopOffer offer = offers.get(i);
                System.out.println("[" + (i + 1) + "] " + ConsoleColor.YELLOW.paint(offer.price().toString())
                        + " | " + offer.item().describe());
            }
            System.out.println("[0] Назад в комнату");
            int choice = readChoice(offers.size());
            if (choice == 0) {
                return;
            }

            ShopOffer offer = offers.get(choice - 1);
            if (!hero.canAfford(offer.price())) {
                System.out.println(ConsoleColor.RED.paint("Недостаточно монет."));
                continue;
            }

            boolean replace = confirmReplacement(hero.getInventory(), offer.item());
            if (game.buyItem(choice - 1, replace)) {
                System.out.println("Покупка совершена. Осталось монет: " + hero.getCoins());
            } else if (offer.item() instanceof Consumable) {
                System.out.println(ConsoleColor.RED.paint("В инвентаре нет места для зелья."));
            }
        }
        System.out.println("Все товары распроданы.");
    }
}
