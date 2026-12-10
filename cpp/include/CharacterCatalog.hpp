#pragma once

#include "BaseCharacter.hpp"
#include "GameRuleException.hpp"

#include <concepts>
#include <cstddef>
#include <memory>
#include <string_view>
#include <utility>
#include <vector>

template <typename T>
    requires std::derived_from<T, BaseCharacter>
class CharacterCatalog
{
private:
    std::vector<std::unique_ptr<T>> m_characters{};

public:
    void Add(std::unique_ptr<T> character)
    {
        if (!character)
        {
            throw GameRuleException{
                "Нельзя добавить пустого персонажа"
            };
        }

        m_characters.push_back(std::move(character));
    }

    std::size_t Size() const
    {
        return m_characters.size();
    }

    // Поиск по имени.
    const T* Find(std::string_view name) const
    {
        for (const auto& character : m_characters)
        {
            if (character->GetName() == name)
            {
                return character.get();
            }
        }

        return nullptr;
    }

    // Поиск по идентификатору.
    const T* Find(int id) const
    {
        for (const auto& character : m_characters)
        {
            if (character->GetId() == id)
            {
                return character.get();
            }
        }

        return nullptr;
    }

    std::vector<std::unique_ptr<T>> ReleaseAll()
    {
        std::vector<std::unique_ptr<T>> released;
        released.swap(m_characters);

        return released;
    }

    // Шаблонный метод.
    template <typename U>
        requires std::derived_from<U, T>
    void TakeAll(CharacterCatalog<U>& other)
    {
        if constexpr (std::same_as<T, U>)
        {
            if (this == &other)
            {
                return;
            }
        }

        m_characters.reserve(
            m_characters.size() + other.Size());

        for (auto& character : other.ReleaseAll())
        {
            m_characters.push_back(std::move(character));
        }
    }
};