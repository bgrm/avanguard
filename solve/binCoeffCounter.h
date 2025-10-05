#include "bignum.h"

#include <vector>

struct BinCoeffCounter
{
	using Counter_t = int64_t;

	static std::vector <BigNum> getCoeffs(int n);

    BinCoeffCounter(int n);
	void increment(int k);
	
	int getN() const;
    BigNum eval(const std::vector <BigNum>& coeffs) const;
	const std::vector <Counter_t>& operator()() const;

private:
    std::vector <Counter_t> T;
};
