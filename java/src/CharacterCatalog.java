import java.util.ArrayList;
import java.util.List;

public class CharacterCatalog<T extends BaseCharacter> {
    private final List<T> characters = new ArrayList<>();

    public void add(T character) {
        if (character == null) {
            throw new GameRuleException(
                    "Нельзя добавить пустого персонажа");
        }

        characters.add(character);
    }

    public int size() {
        return characters.size();
    }

    // Поиск по имени.
    public T find(String name) {
        for (T character : characters) {
            if (character.getName().equals(name)) {
                return character;
            }
        }

        return null;
    }

    // Поиск по идентификатору.
    public T find(int id) {
        for (T character : characters) {
            if (character.getId() == id) {
                return character;
            }
        }

        return null;
    }

    public List<T> releaseAll() {
        List<T> released = new ArrayList<>(characters);
        characters.clear();

        return released;
    }

    // Обобщённый метод.
    public <U extends T> void takeAll(
            CharacterCatalog<U> other) {

        if (this == other) {
            return;
        }

        characters.addAll(other.releaseAll());
    }
}