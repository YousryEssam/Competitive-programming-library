#include "check.h"
#include "../Graphs/Shortest Path Algorithms/Bellman (find SP & return it).cpp"

static std::string runSolve() {
	std::ostringstream out;
	std::streambuf *old = std::cout.rdbuf(out.rdbuf());
	solve();
	std::cout.rdbuf(old);
	return out.str();
}

int main() {
	for (int iter = 0; iter < 40; iter++) {
		n = rnd(2, 7);
		e.clear();
		std::vector<std::vector<ll>> w(n, std::vector<ll>(n, LLONG_MAX));
		int k = rnd(1, 12);
		for (int i = 0; i < k; i++) {
			int a = rnd(0, n - 1), b = rnd(0, n - 1), c = rnd(0, 20);
			e.push_back({a, b, c});
			w[a][b] = std::min(w[a][b], (ll)c);
		}
		m = e.size();
		v = rnd(0, n - 1);
		t = rnd(0, n - 1);

		// reference distances
		std::vector<ll> d(n, LLONG_MAX);
		d[v] = 0;
		for (int round = 0; round < n - 1; round++)
			for (auto &x : e)
				if (d[x.a] < LLONG_MAX && d[x.b] > d[x.a] + x.cost) d[x.b] = d[x.a] + x.cost;

		std::string out = runSolve();
		if (d[t] == LLONG_MAX) {
			CHECK(out.find("No path") != std::string::npos);
			continue;
		}
		size_t colon = out.find(':');
		CHECK(colon != std::string::npos);
		if (colon == std::string::npos) continue;
		std::stringstream path(out.substr(colon + 1));
		std::vector<int> nodes;
		int x;
		while (path >> x) nodes.push_back(x);
		CHECK(!nodes.empty());
		if (nodes.empty()) continue;
		CHECK_EQ(nodes.front(), v);
		CHECK_EQ(nodes.back(), t);
		ll sum = 0;
		for (size_t i = 0; i + 1 < nodes.size(); i++) {
			CHECK(w[nodes[i]][nodes[i + 1]] < LLONG_MAX);
			sum += w[nodes[i]][nodes[i + 1]];
		}
		CHECK_EQ(sum, d[t]);
	}

	// a reachable negative cycle must be reported instead of looping forever
	n = 3, m = 3, v = 0, t = 2;
	e = {{0, 1, 1}, {1, 2, -5}, {2, 1, 1}};
	std::string out = runSolve();
	CHECK(out.find("Negative cycle") != std::string::npos);
	return report("bellman");
}
