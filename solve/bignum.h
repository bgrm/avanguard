#pragma once

#include <vector>

// non-negatives only
class BigNum
{
    using DigitType = int64_t;

public:
    static int evalPercentage(BigNum& a, const BigNum& b);

	BigNum (DigitType n = 0);

	bool operator<(const BigNum& other)	const;
	BigNum& operator+=(const BigNum& other);
	BigNum& operator*=(int m);  // m < REPR_BASE
	BigNum& operator/=(int m);  // m < REPR_BASE
    BigNum operator*(int m) const;
	BigNum operator+(const BigNum& other) const;

private:
	void normalise();
	DigitType operator[] (int i)	const;

	static const int REPR_BASE = 1'000'000'000;
	std::vector <DigitType> T;
};

