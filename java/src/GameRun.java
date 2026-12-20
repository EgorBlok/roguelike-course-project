import java.util.Random;

public final class GameRun {
    public enum State {
        ACTIVE, VICTORY, DEFEAT, CANCELLED
    }

    private static final Random RANDOM = new Random();

    private final Hero hero = new Hero("Рыцарь", 100, 15);
    private final Room[] rooms;
    private int currentRoomIndex = 0;
    private int turn = 1;
    private State state = State.ACTIVE;
    private Battle battle;

    public GameRun() {
        rooms = new Room[] {
            createFirstBattle(),
            Room.createRandomLootRoom(),
            createSecondBattle(),
            new Room(Shop.createDefault()),
            createThirdBattle(),
            Room.createRandomLootRoom(),
            new Room(new Boss("Дракон", 100, 11))
        };
        hero.getInventory().addItem(new HealingPotion());
        hero.getInventory().addItem(new AttackPotion());
        enterRoom();
    }

    private static Room createFirstBattle() {
        if (RANDOM.nextBoolean()) {
            return new Room(new Enemy("Гоблин", 35, 5));
        }
        return new Room(new Enemy("Пещерная крыса", 30, 8));
    }

    private static Room createSecondBattle() {
        if (RANDOM.nextBoolean()) {
            return new Room(new Enemy("Скелет", 40, 7,
                    new EnemyAbility(EnemyAbility.Type.DODGE, 15)));
        }
        return new Room(new Enemy("Разбойник", 45, 7,
                new EnemyAbility(EnemyAbility.Type.CRITICAL_HIT, 20)));
    }

    private static Room createThirdBattle() {
        if (RANDOM.nextBoolean()) {
            return new Room(new Enemy("Орк", 55, 9,
                    new EnemyAbility(EnemyAbility.Type.CRITICAL_HIT, 20)));
        }
        return new Room(new Enemy("Тёмный рыцарь", 60, 9,
                new EnemyAbility(EnemyAbility.Type.DODGE, 10)));
    }

    public Hero getHero() {
        return hero;
    }

    public Room getCurrentRoom() {
        return rooms[currentRoomIndex];
    }

    public int getRoomNumber() {
        return currentRoomIndex + 1;
    }

    public int getRoomCount() {
        return rooms.length;
    }

    public int getTurn() {
        return turn;
    }

    public State getState() {
        return state;
    }

    public boolean isActive() {
        return state == State.ACTIVE;
    }

    public boolean inBattle() {
        return battle != null;
    }

    private void enterRoom() {
        turn = 1;
        battle = getCurrentRoom().createBattle(hero);
    }

    public boolean canAdvance() {
        return isActive() && getCurrentRoom().canLeave() && getRoomNumber() < rooms.length;
    }

    public boolean advance() {
        if (!canAdvance()) {
            return false;
        }
        currentRoomIndex++;
        enterRoom();
        return true;
    }

    private void processBattleResult() {
        if (battle.isActive()) {
            turn++;
            return;
        }

        battle = null;
        if (!hero.isAlive()) {
            state = State.DEFEAT;
        } else if (getCurrentRoom().isBoss()) {
            state = State.VICTORY;
        }
    }

    public boolean performTurn() {
        if (!inBattle()) {
            return false;
        }
        battle.performTurn();
        processBattleResult();
        return true;
    }

    public boolean useItem(int index) {
        if (!isActive()) {
            return false;
        }
        if (!inBattle()) {
            return hero.useItem(index, false);
        }
        if (!battle.useItem(index)) {
            return false;
        }
        processBattleResult();
        return true;
    }

    public boolean pickUpItem(boolean replace) {
        return isActive() && getCurrentRoom().pickUpItem(hero, replace);
    }

    public boolean buyItem(int index, boolean replace) {
        return isActive() && getCurrentRoom().buyItem(index, hero, replace);
    }

    public void cancel() {
        if (!isActive()) {
            return;
        }
        if (inBattle()) {
            battle.cancel();
            battle = null;
        }
        state = State.CANCELLED;
    }
}
