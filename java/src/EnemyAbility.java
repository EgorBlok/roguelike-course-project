public final class EnemyAbility {
    public enum Type {
        NONE, DODGE, CRITICAL_HIT
    }

    private final Type type;
    private final int chance;

    public EnemyAbility() {
        this(Type.NONE, 0);
    }

    public EnemyAbility(Type type, int chance) {
        if (type == null || chance < 0 || chance > 100) {
            throw new GameRuleException("Некорректный тип или шанс способности");
        }
        this.type = type;
        this.chance = chance;
    }

    public boolean tryDodge(int roll) {
        return type == Type.DODGE && roll <= chance;
    }

    public int modifyDamage(int damage, int roll) {
        if (type != Type.CRITICAL_HIT || roll > chance) {
            return damage;
        }
        if (damage > Integer.MAX_VALUE / 2) {
            return Integer.MAX_VALUE;
        }
        return damage * 2;
    }

    public String describe() {
        return switch (type) {
            case NONE -> "без способностей";
            case DODGE -> "уклонение " + chance + "%";
            case CRITICAL_HIT -> "двойной урон " + chance + "%";
        };
    }
}
