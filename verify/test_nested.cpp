#include "check.h"
#include "../Dynamic Programming/Nested.cpp"

// reference: try every way of cutting the topics into consecutive lectures
static std::pair<int, int> bruteNested(const std::vector<int> &topics, int l, int c) {
	int n = topics.size();
	int bestLect = INT_MAX, bestDI = INT_MAX;
	for (int mask = 0; mask < (1 << (n - 1)); mask++) {
		int lect = 1, di = 0, used = 0;
		bool ok = true;
		for (int i = 0; i < n; i++) {
			used += topics[i];
			if (used > l) { ok = false; break; }
			bool cut = (i == n - 1) || (mask >> i) & 1;
			if (cut) {
				int free = l - used;
				if (free == 0) di += 0;
				else if (free <= 10) di += -c;
				else di += (free - 10) * (free - 10);
				used = 0;
				if (i != n - 1) lect++;
			}
		}
		if (!ok) continue;
		if (lect < bestLect || (lect == bestLect && di < bestDI)) bestLect = lect, bestDI = di;
	}
	return {bestLect, bestDI};
}

static std::pair<int, int> runCase(const std::vector<int> &topics, int l, int c) {
	std::stringstream in;
	in << topics.size() << ' ' << l << ' ' << c;
	for (int x : topics) in << ' ' << x;
	in << " 0";
	std::cin.rdbuf(in.rdbuf());

	std::ostringstream out;
	std::streambuf *old = std::cout.rdbuf(out.rdbuf());
	solve2(1);
	std::cout.rdbuf(old);

	std::string s = out.str();
	auto grab = [&](const std::string &key) {
		size_t p = s.find(key);
		if (p == std::string::npos) return INT_MIN;
		std::stringstream ss(s.substr(p + key.size()));
		int v;
		ss >> v;
		return v;
	};
	return {grab("lectures: "), grab("index: ")};
}

int main() {
	// a lecture length above the old fixed 509 columns
	for (int iter = 0; iter < 40; iter++) {
		int n = rnd(1, 7);
		int l = rnd(400, 800);
		int c = rnd(1, 50);
		std::vector<int> topics(n);
		for (auto &x : topics) x = rnd(1, l);
		auto want = bruteNested(topics, l, c);
		auto got = runCase(topics, l, c);
		CHECK_EQ(got.first, want.first);
		CHECK_EQ(got.second, want.second);
	}
	// and a small case
	{
		std::vector<int> topics = {10, 20, 30};
		auto want = bruteNested(topics, 50, 5);
		auto got = runCase(topics, 50, 5);
		CHECK_EQ(got.first, want.first);
		CHECK_EQ(got.second, want.second);
	}
	return report("nested");
}
