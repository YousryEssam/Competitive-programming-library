#include "check.h"
#include "../Miscellaneous/Max Sum of subarray.cpp"

static ll brute(const std::vector<ll> &v) {
	ll best = LLONG_MIN;
	for (size_t i = 0; i < v.size(); i++) {
		ll s = 0;
		for (size_t j = i; j < v.size(); j++) {
			s += v[j];
			best = std::max(best, s);
		}
	}
	return best;
}

int main() {
	// all negative must return the largest element, not 0
	{
		std::vector<ll> v = {-5, -1, -9};
		CHECK_EQ(maxSubArrySum(v), -1LL);
		std::vector<ll> one = {-42};
		CHECK_EQ(maxSubArrySum(one), -42LL);
	}
	for (int iter = 0; iter < 200; iter++) {
		int n = rnd(1, 25);
		std::vector<ll> v(n);
		for (auto &x : v) x = rnd(-20, 20);
		CHECK_EQ(maxSubArrySum(v), brute(v));
	}
	return report("max_subarray");
}
