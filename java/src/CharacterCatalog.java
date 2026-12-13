import java.util.ArrayList;
import java.util.Collections;
import java.util.Comparator;
import java.util.List;

public class CharacterCatalog<T extends BaseCharacter> {
    private final List<T> characters = new ArrayList<>();
    private static final Comparator<BaseCharacter> BY_ATTACK =
            Comparator.comparingInt(character -> character.getAttack());

    public void add(T character) {
        if (character == null) {
            throw new GameRuleException("Нельзя добавить пустого персонажа");
        }
        characters.add(character);
    }

    public int size() {
        return characters.size();
    }

    public T find(String name) {
        return characters.stream()
                .filter(character -> character.getName().equals(name))
                .findFirst().orElse(null);
    }

    public T find(int id) {
        return characters.stream()
                .filter(character -> character.getId() == id)
                .findFirst().orElse(null);
    }

    public T findWeakest() {
        return characters.isEmpty() ? null : Collections.min(characters, BY_ATTACK);
    }

    public T findStrongest() {
        return characters.isEmpty() ? null : Collections.max(characters, BY_ATTACK);
    }

    public void sortByAttack() {
        characters.sort(BY_ATTACK);
    }

    public int removeDefeated() {
        int oldSize = characters.size();
        characters.removeIf(character -> !character.isAlive());
        return oldSize - characters.size();
    }

    public List<Integer> getAttacks() {
        return characters.stream()
                .map(character -> character.getAttack()).toList();
    }

    public List<T> getCharacters() {
        return Collections.unmodifiableList(characters);
    }

    public List<T> releaseAll() {
        List<T> released = new ArrayList<>(characters);
        characters.clear();
        return released;
    }

    public <U extends T> void takeAll(CharacterCatalog<U> other) {
        if (this == other) {
            return;
        }
        characters.addAll(other.releaseAll());
    }
}
