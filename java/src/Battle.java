import java.util.Random;

public final class Battle {
    public enum State {
        ACTIVE, VICTORY, DEFEAT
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
        System.out.print(attacker.getName() + " наносит " + damage + " урона.");
        if (damage > attacker.getAttack()) {
            System.out.print(" Критический удар!");
        }
        System.out.println();
    }

    private void completeVictory() {
        state = State.VICTORY;
        int reward = enemy.getReward();
        hero.addCoins(reward);
        System.out.println("Победа! Награда: " + reward + " монет.");

        int oldHealth = hero.getHealth();
        hero.onVictory();
        if (hero.getHealth() > oldHealth) {
            System.out.println("Талисман восстановил " + (hero.getHealth() - oldHealth) + " HP.");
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

        strike(enemy, hero);
        if (!hero.isAlive()) {
            state = State.DEFEAT;
            System.out.println("Поражение! Герой погиб.");
        }
        return state;
    }

    public boolean isActive() {
        return state == State.ACTIVE;
    }
}
