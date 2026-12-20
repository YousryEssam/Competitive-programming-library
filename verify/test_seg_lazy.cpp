#include "check.h"
#include "../Data Structures/Segment Tree Lazy.cpp"

int main() {
	for (int iter = 0; iter < 40; iter++) {
		int n = rnd(1, 40);
		std::vector<ll> a(n);
		for (auto &x : a) x = rnd(-10, 10);
		LazySegTree seg(a);
		std::vector<ll> brute = a;
		for (int step = 0; step < 200; step++) {
			int l = rnd(0, n - 1), r = rnd(0, n - 1);
			if (l > r) std::swap(l, r);
			if (rnd(0, 1)) {
				ll val = rnd(-10, 10);
				seg.add(l, r, val);
				for (int i = l; i <= r; i++) brute[i] += val;
			} else {
				ll want = 0, got = seg.query(l, r);
				for (int i = l; i <= r; i++) want += brute[i];
				CHECK_EQ(got, want);
			}
		}
		ll want = std::accumulate(brute.begin(), brute.end(), 0LL);
		CHECK_EQ(seg.query(0, n - 1), want);
	}
	return report("seg_lazy");
}
