#include "check.h"
#include "../Graphs/Shortest Path Algorithms/Dijkstra with struct.cpp"

static std::vector<ll> refAll(int n, const std::vector<std::array<ll, 3>> &es, int s) {
	std::vector<ll> d(n, LLONG_MAX);
	d[s] = 0;
	for (int round = 0; round < n - 1; round++)
		for (auto &e : es)
			if (d[e[0]] < LLONG_MAX && d[e[1]] > d[e[0]] + e[2]) d[e[1]] = d[e[0]] + e[2];
	return d;
}

int main() {
	for (int iter = 0; iter < 40; iter++) {
		int nodes = rnd(2, 9);          // more than the old hardcoded 26 is not needed, but any size must work
		initGraph(nodes);
		std::vector<std::array<ll, 3>> es;
		int k = rnd(0, 20);
		for (int i = 0; i < k; i++) {
			int a = rnd(0, nodes - 1), b = rnd(0, nodes - 1);
			ll w = rnd(0, 20);
			addEdge(a, b, w);
			es.push_back({(ll)a, (ll)b, w});
		}
		for (int s = 0; s < nodes; s++) {
			auto ref = refAll(nodes, es, s);
			for (int t = 0; t < nodes; t++) {
				ll want = ref[t] == LLONG_MAX ? -1 : ref[t];
				CHECK_EQ(dijkstra(s, t), want);
			}
		}
	}
	return report("dijkstra_struct");
}
