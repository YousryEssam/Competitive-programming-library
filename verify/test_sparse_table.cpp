#include "check.h"
#include "../Data Structures/sparse table.cpp"

int main() {
	for (int iter = 0; iter < 40; iter++) {
		int n = rnd(1, 60);
		std::vector<int> a(n);
		for (auto &x : a) x = rnd(-1000, 1000);

		std::stringstream in;
		in << n;
		for (int x : a) in << ' ' << x;
		std::cin.rdbuf(in.rdbuf());

		logSize = 0;
		arr.clear();
		bin_log.clear();
		table.clear();
		intiSparseTable();

		for (int step = 0; step < 60; step++) {
			int L = rnd(0, n - 1), R = rnd(0, n - 1);
			if (L > R) std::swap(L, R);
			int want = *std::min_element(a.begin() + L, a.begin() + R + 1);
			CHECK_EQ(query(L, R), want);
		}
	}
	return report("sparse_table");
}
