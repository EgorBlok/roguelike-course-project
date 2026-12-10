#include "Coins.hpp"
#include "GameRuleException.hpp"

#include <limits>
#include <ostream>

Coins::Coins(int amount)
    : m_amount{ amount }
{
    if (amount < 0)
    {
        throw GameRuleException{
            "Количество монет не может быть отрицательным"
        };
    }
}

int Coins::GetAmount() const
{
    return m_amount;
}

Coins& Coins::operator+=(const Coins& other)
{
    if (other.m_amount >
        std::numeric_limits<int>::max() - m_amount)
    {
        throw GameRuleException{
            "Переполнение количества монет"
        };
    }

    m_amount += other.m_amount;
    return *this;
}

Coins operator+(Coins left, const Coins& right)
{
    left += right;
    return left;
}

std::ostream& operator<<(
    std::ostream& out, const Coins& coins)
{
    return out << coins.m_amount << " монет";
}