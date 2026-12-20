#include "check.h"
#include "../Math/LinearSieve.cpp"

int main() {
	N = 20000;
	prime.clear();
	linear_sieve();

	auto isPrime = [](int x) {
		if (x < 2) return false;
		for (int d = 2; (ll)d * d <= x; d++)
			if (x % d == 0) return false;
		return true;
	};
	for (int i = 0; i < N; i++) CHECK_EQ((bool)all_primes[i], isPrime(i));

	std::vector<int> want;
	for (int i = 2; i < N; i++) if (isPrime(i)) want.push_back(i);
	CHECK(prime == want);
	return report("sieve");
}
