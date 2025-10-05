#include "binCoeffCounter.h"

#include <ranges>

std::vector <BigNum> BinCoeffCounter::getCoeffs(int n)
{
	std::vector <BigNum> coeffs;
    int middleK = n / 2;
    BigNum x { 1 };

	for (int k : std::views::iota(1, middleK + 1))
    {
        x *= n - k + 1;
        x /= k;
        coeffs.push_back(x);
    }
	return coeffs;
}

BinCoeffCounter::BinCoeffCounter(int n)
: T(n+1, 0)
{}

void BinCoeffCounter::increment(int k)
{
	++T[k];
}

int BinCoeffCounter::getN() const
{
	return T.size() - 1;
}

BigNum BinCoeffCounter::eval(const std::vector <BigNum>& coeffs) const
{
	BigNum sum { 0 };
	int k = 0, k2 = getN();
	
	for (auto cf : coeffs)
	{
		auto count = T[k] + T[k2] * (k != k2);

		sum += cf *= count;

		++k, --k2;
	}

	return sum;
}

const std::vector <BinCoeffCounter::Counter_t>& BinCoeffCounter::operator()() const
{
	return T;
}