import java.util.Scanner;

public class Main {
    public static void main(String[] args) {
        try (Scanner input = new Scanner(System.in)) {
            ConsoleUI ui = new ConsoleUI(input);
            ui.run();
        } catch (GameRuleException e) {
            System.err.println("Ошибка игры: " + e.getMessage());
        }
    }
}
