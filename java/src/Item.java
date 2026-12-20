public interface Item {
    String getName();
    String getDescription();

    default String describe() {
        return getName() + " - " + getDescription();
    }
}
