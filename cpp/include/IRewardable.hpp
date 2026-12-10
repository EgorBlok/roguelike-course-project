#pragma once

class IRewardable
{
public:
    virtual ~IRewardable() noexcept = default;
    virtual int GetReward() const = 0;
};
