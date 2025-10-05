#pragma once

class IntegerSeqHash
{
public:
    void add(long long element)
    {
        element += DIGIT_OFFSET;
        hash = (hash * BASE + element) % MOD;
    }

    long long operator()() const
    {
        return hash;
    }

private:
    static const auto DIGIT_OFFSET = 5;
    static const auto BASE = 113;
    static const auto MOD = 1'000'000'007;

    long long hash = 0;
};