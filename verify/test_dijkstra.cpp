#include "check.h"
#include "../Graphs/Shortest Path Algorithms/Dijkstra.cpp"

// reference: bellman-ford, returns -1 when the node is unreachable
static std::vector<std::vector<ll>> refAll(int n, const std::vector<std::array<int, 3>> &es) {
	std::vector<std::vector<ll>> d(n + 1, std::vector<ll>(n + 1, -1));
	for (int s = 1; s <= n; s++) {
		std::vector<ll> dist(n + 1, LLONG_MAX);
		dist[s] = 0;
		for (int round = 0; round < n - 1; round++)
			for (auto &e : es)
				if (dist[e[0]] < LLONG_MAX && dist[e[1]] > dist[e[0]] + e[2])
					dist[e[1]] = dist[e[0]] + e[2];
		for (int t = 1; t <= n; t++) d[s][t] = dist[t] == LLONG_MAX ? -1 : dist[t];
	}
	return d;
}

int main() {
	for (int iter = 0; iter < 60; iter++) {
		n = rnd(1, 8);
		edge.assign(n + 1, {});
		std::vector<std::array<int, 3>> es;
		int k = rnd(0, 15);
		for (int i = 0; i < k; i++) {
			int a = rnd(1, n), b = rnd(1, n), c = rnd(0, 20);
			es.push_back({a, b, c});
			edge[a].push_back({c, b});
		}
		m = k;
		auto ref = refAll(n, es);
		for (int s = 1; s <= n; s++)
			for (int t = 1; t <= n; t++) {
				source = s;
				target = t;
				CHECK_EQ(Dijkstra(), ref[s][t]);
			}
		// a node number outside 1..n has no path
		source = 1, target = 0;
		CHECK_EQ(Dijkstra(), -1LL);
		source = 1, target = n + 1;
		CHECK_EQ(Dijkstra(), -1LL);
	}
	return report("dijkstra");
}
