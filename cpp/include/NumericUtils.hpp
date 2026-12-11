#pragma once

#include "GameRuleException.hpp"

#include <concepts>

template <typename T>
concept Numeric =
    (std::integral<T> || std::floating_point<T>)
    && !std::same_as<T, bool>;

template <Numeric T>
double Percent(T part, T whole)
{
    if (whole == 0)
    {
        throw GameRuleException{
            "Деление на ноль при вычислении процента"
        };
    }

    return 100.0 * static_cast<double>(part)
        / static_cast<double>(whole);
}