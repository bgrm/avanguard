#include "bignum.h"

#include <ranges>
#include <algorithm>

BigNum::BigNum (DigitType n)
{
	T.resize(0);
	if (n == 0)
		T.push_back(0);
	for (; n != 0; n /= REPR_BASE)
		T.push_back(n % REPR_BASE);
}

void BigNum::normalise()
{
	while (T.size() > 1 and T.back() == 0)
		T.pop_back();
}

BigNum::DigitType BigNum::operator[] (int i) const
{
	return i < T.size() ? T[i] : 0;
}	

bool BigNum::operator<(const BigNum& other)	const
{
	if (T.size() != other.T.size())
		return T.size() < other.T.size();
	else
		return std::ranges::lexicographical_compare(std::views::reverse(T), std::views::reverse(other.T));
}		

BigNum& BigNum::operator+= (const BigNum& other)
{
	T.resize(std::max(T.size(), other.T.size()), 0);
	bool carry = false;
	int otherIndex = 0;

	for (auto& digit : T)
	{
		digit += carry + other[otherIndex++];
		carry = digit >= REPR_BASE;
		digit %= REPR_BASE;
	}
	if (carry)
		T.push_back(1);

	return *this;
}

BigNum& BigNum::operator*= (int m) // m < REPR_BASE
{
	DigitType carry = 0;
	for (auto& digit : T)
	{
		int64_t value = digit * m + carry;
		digit = value % REPR_BASE;
		carry = value / REPR_BASE;
	}
	T.push_back(carry);
	normalise();

	return *this;
}

BigNum& BigNum::operator/= (int m)	// m < REPR_BASE
{
	DigitType mod = 0;
	for (auto& digit : std::views::reverse(T))
	{
		int64_t value = mod * REPR_BASE + digit;
		digit = value / m;
		mod = value % m;
	}
	normalise();

	return *this;
}
    
BigNum BigNum::operator*(int m) const
{
	BigNum ret { *this };
	ret *= m;
	return ret;
}

BigNum BigNum::operator+ (const BigNum& other) const
{
	BigNum res { *this };
	res += other;
	return res;
}

int BigNum::evalPercentage(BigNum& nominator, const BigNum& denominator)
{
	static const int DECIMAL = 1000;

	nominator *= DECIMAL;
	int lower = -1, higherEqual = DECIMAL; // binsearch the promile equivallence of nom/den
	
	while (higherEqual - lower > 1)
	{
		int mid = (lower + higherEqual) / 2;
		BigNum x = denominator * mid;
		(x < nominator ? lower : higherEqual) = mid;
	}

	bool borderValue = higherEqual == 0 or higherEqual == DECIMAL;
	int percentage = (higherEqual + 5) / 10;

	if (percentage == 0 and not borderValue)
		++percentage;

	if (percentage == 100 and not borderValue)
		--percentage;

	return percentage;
}
