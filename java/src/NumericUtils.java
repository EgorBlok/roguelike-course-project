public final class NumericUtils {
    private NumericUtils() {
    }

    public static <T extends Number> double percent(
            T part, T whole) {

        if (whole.doubleValue() == 0.0) {
            throw new GameRuleException(
                    "Деление на ноль при вычислении процента");
        }

        return 100.0 * part.doubleValue()
                / whole.doubleValue();
    }
}