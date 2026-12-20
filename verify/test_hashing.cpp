#include "check.h"
#include "../Strings/Hashing.cpp"

int main() {
	const ll MOD = 1000000009LL, BASE = 31;
	for (int iter = 0; iter < 40; iter++) {
		int n = rnd(1, 40);
		std::string s;
		for (int i = 0; i < n; i++) s += char('a' + rnd(0, 3));
		hashing h(s, MOD, BASE);
		for (int q = 0; q < 40; q++) {
			int l = rnd(1, n), r = rnd(1, n);
			if (l > r) std::swap(l, r);
			std::string sub = s.substr(l - 1, r - l + 1);
			hashing hs(sub, MOD, BASE);
			// the hash of a range must equal the hash of that substring
			CHECK_EQ(h.getHash(l, r), hs.getHash(1, (ll)sub.size()));
			// and two equal-length ranges are equal only when the strings are
			int l2 = rnd(1, n), r2 = l2 + (r - l);
			if (r2 <= n) {
				std::string sub2 = s.substr(l2 - 1, r2 - l2 + 1);
				bool sameHash = h.getHash(l, r) == h.getHash(l2, r2);
				bool sameStr = sub == sub2;
				if (!sameStr) CHECK(!sameHash);   // no collision expected on this alphabet
				if (sameStr) CHECK(sameHash);
			}
		}
	}
	return report("hashing");
}
