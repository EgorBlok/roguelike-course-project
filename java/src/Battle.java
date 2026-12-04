public class Battle {
    private final Hero hero;
    private final Enemy enemy;
    private boolean finished;

    public Battle(Hero hero, Enemy enemy) {
        if (hero == null || enemy == null || !hero.isAlive() || !enemy.isAlive()) {
            throw new GameRuleException("Для начала боя нужны два живых участника");
        }
        this.hero = hero;
        this.enemy = enemy;
    }

    // Выдача награды через интерфейс, независимо от вида противника.
    private static void giveReward(Hero hero, Rewardable defeated) {
        int reward = defeated.getReward();
        hero.addCoins(reward);
        System.out.println("Награда: " + reward + " монет");
    }

    private void completeVictory() {
        finished = true;
        System.out.println(enemy.getName() + " побеждён!");
        giveReward(hero, enemy);
        Talisman talisman = hero.getInventory().getActiveTalisman();
        if (talisman != null) {
            int oldHealth = hero.getHealth();
            talisman.onVictory(hero);
            if (hero.getHealth() > oldHealth) {
                System.out.println("Талисман восстановил " + (hero.getHealth() - oldHealth) + " HP");
            }
        }
    }

    public void playRound() {
        if (finished || !hero.isAlive() || !enemy.isAlive()) {
            throw new GameRuleException("Нельзя продолжить завершённый бой");
        }
        hero.setEnemy(enemy);
        hero.attackEnemy();
        if (!enemy.isAlive()) {
            completeVictory();
            return;
        }
        int damage = enemy.attack();
        hero.takeDamage(damage);
        System.out.println(enemy.getName() + " атакует: " + damage
                + " урона, HP героя: " + hero.getHealth());
        if (!hero.isAlive()) {
            finished = true;
            System.out.println("Герой побеждён. Поражение!");
        }
    }

    public boolean isFinished() {
        return finished;
    }
}
