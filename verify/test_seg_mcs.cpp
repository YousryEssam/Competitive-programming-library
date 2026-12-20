#include "check.h"
#include "../Data Structures/MCS Segment Tree.cpp"

// brute force: best sum of a consecutive block inside v[l..r]
static ll bruteBest(const std::vector<ll> &v, int l, int r) {
	ll best = LLONG_MIN;
	for (int i = l; i <= r; i++) {
		ll s = 0;
		for (int j = i; j <= r; j++) {
			s += v[j];
			best = std::max(best, s);
		}
	}
	return best;
}

int main() {
	for (int iter = 0; iter < 40; iter++) {
		n = rnd(1, 12);
		v.assign(n + 1, 0);
		for (int i = 1; i <= n; i++) v[i] = rnd(-10, 10);
		seg.assign(4 * n + 100, nodeData());
		buildSegTree();
		for (int step = 0; step < 40; step++) {
			l = rnd(1, n), r = rnd(1, n);
			if (l > r) std::swap(l, r);
			nodeData got = infoQuery();
			CHECK_EQ(got.nodeAns, bruteBest(v, (int)l, (int)r));
		}
	}
	return report("seg_mcs");
}
