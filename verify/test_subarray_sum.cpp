#include "check.h"
#include "../Miscellaneous/AllSubArraySum.cpp"

static ll brute(const std::vector<ll> &a, ll MOD) {
	ll sum = 0;
	for (size_t i = 0; i < a.size(); i++) {
		ll s = 0;
		for (size_t j = i; j < a.size(); j++) {
			s = (s + a[j]) % MOD;
			sum = (sum + s) % MOD;
		}
	}
	return sum;
}

int main() {
	const ll MOD = 1000000007LL;
	// large values that overflow a naive product
	{
		std::vector<ll> a = {1000000000LL, 1000000000LL, 1000000000LL, 1000000000LL};
		CHECK_EQ(SubArraySum(a, MOD), brute(a, MOD));
	}
	for (int iter = 0; iter < 100; iter++) {
		int n = rnd(1, 30);
		std::vector<ll> a(n);
		for (auto &x : a) x = rnd(0, 1000000000);
		CHECK_EQ(SubArraySum(a, MOD), brute(a, MOD));
	}
	return report("subarray_sum");
}
