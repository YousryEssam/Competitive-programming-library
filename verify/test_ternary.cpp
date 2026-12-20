#include "check.h"
#include "../Miscellaneous/Ternary Search.cpp"

int main() {
	// cost(i) = (i - 7)^2, so the minimum is at index 7
	for (int n = 9; n <= 60; n++) {
		auto [idx, val] = ternaryDiscrete(n);
		CHECK_EQ(idx, 7);
		CHECK_EQ(val, 0LL);
	}
	return report("ternary");
}
