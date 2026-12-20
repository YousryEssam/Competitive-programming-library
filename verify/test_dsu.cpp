#include "check.h"
#include "../Graphs/Graph Data structures/DSU.cpp"
#include "../Graphs/Graph Data structures/DSU (Struct).cpp"

// reference: plain array, no compression, no union by size
struct NaiveDSU {
	std::vector<int> c;
	explicit NaiveDSU(int n) : c(n) { std::iota(c.begin(), c.end(), 0); }
	void join(int a, int b) {
		int ca = c[a], cb = c[b];
		for (auto &x : c) if (x == cb) x = ca;
	}
	bool same(int a, int b) const { return c[a] == c[b]; }
	int size(int x) const { return (int)std::count(c.begin(), c.end(), c[x]); }
};

int main() {
	for (int iter = 0; iter < 60; iter++) {
		int N = rnd(1, 60);

		// 1) the array based DSU
		init(N);
		NaiveDSU ref(N);
		for (int step = 0; step < 300; step++) {
			int a = rnd(0, N - 1), b = rnd(0, N - 1);
			if (rnd(0, 1)) {
				join(a, b);
				ref.join(a, b);
			} else {
				CHECK_EQ(getparent(a) == getparent(b), ref.same(a, b));
			}
		}
		for (int i = 0; i < N; i++) CHECK_EQ(siz[getparent(i)], ref.size(i));

		// 2) the struct DSU
		DSU d(N);
		NaiveDSU ref2(N);
		for (int step = 0; step < 300; step++) {
			int a = rnd(0, N - 1), b = rnd(0, N - 1);
			if (rnd(0, 1)) {
				d.unite(a, b);
				ref2.join(a, b);
			} else {
				CHECK_EQ(d.same_set(a, b), ref2.same(a, b));
			}
		}
		for (int i = 0; i < N; i++) CHECK_EQ(d.size(i), ref2.size(i));
	}
	return report("dsu");
}
