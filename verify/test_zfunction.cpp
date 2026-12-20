#include "check.h"
#include "../Strings/Z-Function.cpp"

static std::vector<int> bruteZ(const std::string &s) {
	std::vector<int> z(s.size(), 0);
	for (size_t i = 1; i < s.size(); i++)
		while (i + z[i] < s.size() && s[z[i]] == s[i + z[i]]) z[i]++;
	return z;
}

int main() {
	for (int iter = 0; iter < 60; iter++) {
		int n = rnd(1, 30);
		std::string s;
		for (int i = 0; i < n; i++) s += char('a' + rnd(0, 2));
		CHECK(Z_fun(s) == bruteZ(s));

		int k = rnd(1, 4);
		std::string sub = s.substr(rnd(0, n - 1), std::min(k, n));
		std::vector<int> got = match_substring(s, sub);
		std::vector<int> want;
		for (size_t i = 0; i + sub.size() <= s.size(); i++)
			if (s.compare(i, sub.size(), sub) == 0) want.push_back((int)i);
		CHECK(got == want);
	}
	return report("z_function");
}
