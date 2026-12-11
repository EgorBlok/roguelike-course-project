public final class Coins implements Comparable<Coins> {
    private final int amount;

    public Coins() {
        this(0);
    }

    public Coins(int amount) {
        if (amount < 0) {
            throw new GameRuleException(
                    "Количество монет не может быть отрицательным");
        }

        this.amount = amount;
    }

    // Доступ в пределах пакета (package-private).
    int getAmount() {
        return amount;
    }

    public Coins plus(Coins other) {
        if (other.amount > Integer.MAX_VALUE - amount) {
            throw new GameRuleException(
                    "Переполнение количества монет");
        }

        return new Coins(amount + other.amount);
    }

    @Override
    public int compareTo(Coins other) {
        return Integer.compare(amount, other.amount);
    }

    @Override
    public boolean equals(Object obj) {
        if (this == obj) {
            return true;
        }

        if (!(obj instanceof Coins other)) {
            return false;
        }

        return amount == other.amount;
    }

    @Override
    public int hashCode() {
        return Integer.hashCode(amount);
    }

    @Override
    public String toString() {
        return amount + " монет";
    }
}