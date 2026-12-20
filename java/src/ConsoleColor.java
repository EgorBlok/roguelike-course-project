public enum ConsoleColor {
    RED(91), GREEN(92), YELLOW(93), CYAN(96);

    private static final boolean ENABLED = System.console() != null
            && System.getenv("NO_COLOR") == null
            && !"dumb".equals(System.getenv("TERM"));

    private final String code;

    ConsoleColor(int number) {
        code = "\033[" + number + "m";
    }

    public String paint(String text) {
        if (!ENABLED) {
            return text;
        }
        return code + text + "\033[0m";
    }
}
