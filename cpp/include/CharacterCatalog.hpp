#pragma once

#include "BaseCharacter.hpp"
#include "GameRuleException.hpp"

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <iterator>
#include <memory>
#include <span>
#include <string_view>
#include <utility>
#include <vector>

template <typename T>
    requires std::derived_from<T, BaseCharacter>
class CharacterCatalog
{
private:
    std::vector<std::unique_ptr<T>> m_characters{};

    inline static constexpr auto BY_ATTACK =
        [](const auto& left, const auto& right)
        {
            return left->GetAttack() < right->GetAttack();
        };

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

    const T* Find(std::string_view name) const
    {
        const auto found = std::ranges::find_if(
            m_characters, [name](const auto& character)
            {
                return character->GetName() == name;
            });
        return found == m_characters.end() ? nullptr : found->get();
    }

    const T* Find(int id) const
    {
        const auto found = std::ranges::find_if(
            m_characters, [id](const auto& character)
            {
                return character->GetId() == id;
            });
        return found == m_characters.end() ? nullptr : found->get();
    }

    const T* FindWeakest() const
    {
        const auto found = std::ranges::min_element(m_characters, BY_ATTACK);
        return found == m_characters.end() ? nullptr : found->get();
    }

    const T* FindStrongest() const
    {
        const auto found = std::ranges::max_element(m_characters, BY_ATTACK);
        return found == m_characters.end() ? nullptr : found->get();
    }

    void SortByAttack()
    {
        std::ranges::sort(m_characters, BY_ATTACK);
    }

    std::size_t RemoveDefeated()
    {
        return std::erase_if(m_characters, [](const auto& character)
        {
            return !character->IsAlive();
        });
    }

    std::vector<int> GetAttacks() const
    {
        std::vector<int> attacks;
        attacks.reserve(m_characters.size());
        std::ranges::transform(m_characters, std::back_inserter(attacks),
            [](const auto& character) { return character->GetAttack(); });
        return attacks;
    }

    std::span<const std::unique_ptr<T>> GetCharacters() const
    {
        return m_characters;
    }

    std::vector<std::unique_ptr<T>> ReleaseAll()
    {
        std::vector<std::unique_ptr<T>> released;
        released.swap(m_characters);
        return released;
    }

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
        m_characters.reserve(m_characters.size() + other.Size());
        auto released = other.ReleaseAll();
        std::ranges::move(released, std::back_inserter(m_characters));
    }
};
