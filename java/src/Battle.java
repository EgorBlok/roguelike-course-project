import java.util.Random;

public final class Battle {
    public enum State {
        ACTIVE, VICTORY, DEFEAT, CANCELLED
    }

    private static final Random RANDOM = new Random();
    private final Hero hero;
    private final Enemy enemy;
    private State state = State.ACTIVE;

    public Battle(Hero hero, Enemy enemy) {
        if (hero == null || enemy == null || !hero.isAlive() || !enemy.isAlive()) {
            throw new GameRuleException("Для начала боя нужны два живых участника");
        }
        this.hero = hero;
        this.enemy = enemy;
    }

    private static int rollPercent() {
        return RANDOM.nextInt(100) + 1;
    }

    private void strike(BaseCharacter attacker, BaseCharacter target) {
        if (target.tryDodge(rollPercent())) {
            System.out.println(target.getName() + " уклоняется от атаки!");
            return;
        }

        int damage = attacker.calculateAttack(rollPercent());
        target.takeDamage(damage);
        System.out.print(attacker.getName() + " наносит " + ConsoleColor.RED.paint(damage + " урона."));
        if (damage > attacker.getAttack()) {
            System.out.print(ConsoleColor.RED.paint(" Критический удар!"));
        }
        System.out.println();
    }

    private void finish(State result) {
        state = result;
        hero.resetAttackBonus();
    }

    public void cancel() {
        if (isActive()) {
            finish(State.CANCELLED);
        }
    }

    private void completeVictory() {
        finish(State.VICTORY);
        int reward = enemy.getReward();
        hero.addCoins(reward);
        System.out.println(ConsoleColor.GREEN.paint("Победа! ")
                + ConsoleColor.YELLOW.paint("Награда: " + reward + " монет."));

        int oldHealth = hero.getHealth();
        hero.onVictory();
        if (hero.getHealth() > oldHealth) {
            System.out.println(ConsoleColor.GREEN.paint(
                    "Талисман восстановил " + (hero.getHealth() - oldHealth) + " HP."));
        }
    }

    public State performTurn() {
        if (!isActive()) {
            throw new GameRuleException("Нельзя продолжить завершённый бой");
        }

        strike(hero, enemy);
        if (!enemy.isAlive()) {
            completeVictory();
            return state;
        }

        enemyTurn();
        return state;
    }

    public boolean useItem(int index) {
        if (!isActive()) {
            return false;
        }

        int oldHealth = hero.getHealth();
        int oldAttack = hero.getAttack();
        if (!hero.useItem(index, true)) {
            return false;
        }

        if (hero.getHealth() > oldHealth) {
            System.out.println(ConsoleColor.GREEN.paint(
                    "Восстановлено " + (hero.getHealth() - oldHealth) + " HP."));
        }
        if (hero.getAttack() > oldAttack) {
            System.out.println("Атака до конца боя: " + hero.getAttack() + ".");
        }
        enemyTurn();
        return true;
    }

    private void enemyTurn() {
        strike(enemy, hero);
        if (!hero.isAlive()) {
            finish(State.DEFEAT);
        }
    }

    public boolean isActive() {
        return state == State.ACTIVE;
    }
}
