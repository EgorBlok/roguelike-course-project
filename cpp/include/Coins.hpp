#pragma once

#include <compare>
#include <iosfwd>

class Coins
{
private:
    int m_amount{ 0 };

public:
    Coins() = default;
    explicit Coins(int amount);

    int GetAmount() const;

    Coins& operator+=(const Coins& other);

    bool operator==(const Coins& other) const = default;
    auto operator<=>(const Coins& other) const = default;

    friend std::ostream& operator<<(
        std::ostream& out, const Coins& coins);
};

Coins operator+(Coins left, const Coins& right);