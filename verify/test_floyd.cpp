#include "check.h"
#include "../Graphs/Shortest Path Algorithms/Floyd.cpp"

static const ll INF = Floyd::INF;

// reference all pairs shortest path: one dijkstra per source (weights are positive)
static std::vector<std::vector<ll>> refMinCost(const std::vector<std::vector<ll>> &w) {
	int n = w.size();
	std::vector<std::vector<ll>> d(n, std::vector<ll>(n, INF));
	for (int s = 0; s < n; s++) {
		d[s][s] = 0;
		std::priority_queue<std::pair<ll, int>, std::vector<std::pair<ll, int>>, std::greater<>> pq;
		pq.push({0, s});
		while (!pq.empty()) {
			auto [c, u] = pq.top();
			pq.pop();
			if (c != d[s][u]) continue;
			for (int v = 0; v < n; v++)
				if (w[u][v] < INF && d[s][v] > c + w[u][v]) {
					d[s][v] = c + w[u][v];
					pq.push({d[s][v], v});
				}
		}
	}
	return d;
}

// every simple path from u, keeping the heaviest / lightest edge on it
static void walkPaths(int u, const std::vector<std::vector<ll>> &w, std::vector<char> &used,
		      ll mxEdge, ll mnEdge, int depth, std::vector<ll> &bestMax, std::vector<ll> &bestMin) {
	if (depth > 0) {
		bestMax[u] = std::min(bestMax[u], mxEdge);
		bestMin[u] = std::max(bestMin[u], mnEdge);
	}
	for (int v = 0; v < (int)w.size(); v++) {
		if (v == u || used[v] || w[u][v] >= INF) continue;
		used[v] = 1;
		ll nmx = depth == 0 ? w[u][v] : std::max(mxEdge, w[u][v]);
		ll nmn = depth == 0 ? w[u][v] : std::min(mnEdge, w[u][v]);
		walkPaths(v, w, used, nmx, nmn, depth + 1, bestMax, bestMin);
		used[v] = 0;
	}
}

// every path of a DAG, keeping the largest sum
static void walkDag(int start, int u, const std::vector<std::vector<ll>> &w, ll sum, int depth,
		    std::vector<std::vector<ll>> &best) {
	if (depth > 0) best[start][u] = std::max(best[start][u], sum);
	for (int v = 0; v < (int)w.size(); v++)
		if (w[u][v] < INF) walkDag(start, v, w, sum + w[u][v], depth + 1, best);
}

int main() {
	for (int iter = 0; iter < 25; iter++) {
		int n = rnd(2, 6);
		std::vector<std::vector<ll>> w(n, std::vector<ll>(n, INF));
		for (int i = 0; i < n; i++) w[i][i] = 0;
		int edges = rnd(1, n * n);
		for (int i = 0; i < edges; i++) {
			int a = rnd(0, n - 1), b = rnd(0, n - 1);
			if (a == b) continue;
			w[a][b] = std::min(w[a][b], (ll)rnd(1, 20));
		}
		auto ref = refMinCost(w);

		// 1) min cost
		Floyd f(n, INF);
		for (int u = 0; u < n; u++)
			for (int v = 0; v < n; v++)
				if (u != v && w[u][v] < INF) f.addEdge(u, v, w[u][v]);
		f.floydMinCost();
		for (int u = 0; u < n; u++)
			for (int v = 0; v < n; v++) CHECK_EQ(f.edg[u][v], ref[u][v]);

		// 2) min cost with the path itself
		Floyd g(n, INF);
		for (int u = 0; u < n; u++)
			for (int v = 0; v < n; v++)
				if (u != v && w[u][v] < INF) g.addEdge(u, v, w[u][v]);
		g.floydWithPath();
		for (int u = 0; u < n; u++)
			for (int v = 0; v < n; v++) {
				CHECK_EQ(g.edg[u][v], ref[u][v]);
				if (g.edg[u][v] >= INF) continue;
				// the hops must be real edges and must add up to the distance
				ll sum = 0;
				int cur = u, steps = 0;
				while (cur != v) {
					int nx = g.nxt[cur][v];
					CHECK(nx >= 0);
					if (nx < 0) break;
					CHECK(w[cur][nx] < INF);
					sum += w[cur][nx];
					cur = nx;
					CHECK(++steps <= n);
					if (steps > n) break;
				}
				CHECK_EQ(cur, v);
				CHECK_EQ(sum, g.edg[u][v]);
			}

		// 3) transitive closure
		Floyd t(n, 0);
		for (int u = 0; u < n; u++)
			for (int v = 0; v < n; v++)
				if (u != v && w[u][v] < INF) t.addEdge(u, v, 1);
		t.floydTransitiveClosure();
		for (int u = 0; u < n; u++)
			for (int v = 0; v < n; v++) CHECK_EQ(t.edg[u][v] == 1, ref[u][v] < INF);

		// 4) + 5) bottleneck and widest path, checked against every simple path
		Floyd bn(n, INF), wd(n, 0);
		for (int u = 0; u < n; u++)
			for (int v = 0; v < n; v++)
				if (u != v && w[u][v] < INF) bn.addEdge(u, v, w[u][v]), wd.addEdge(u, v, w[u][v]);
		bn.floydMinMax();
		wd.floydMaxMin();
		for (int s = 0; s < n; s++) {
			std::vector<ll> bestMax(n, INF), bestMin(n, 0);
			std::vector<char> used(n, 0);
			used[s] = 1;
			walkPaths(s, w, used, 0, INF, 0, bestMax, bestMin);
			for (int v = 0; v < n; v++) {
				if (v == s) continue;
				CHECK_EQ(bn.edg[s][v], bestMax[v]);
				CHECK_EQ(wd.edg[s][v], bestMin[v]);
			}
		}

		// 6) longest path in a DAG (edges only go from a lower to a higher index)
		std::vector<std::vector<ll>> dag(n, std::vector<ll>(n, INF));
		for (int u = 0; u < n; u++)
			for (int v = u + 1; v < n; v++)
				if (rnd(0, 2) == 0) dag[u][v] = rnd(1, 10);
		std::vector<std::vector<ll>> best(n, std::vector<ll>(n, Floyd::NEG));
		for (int s = 0; s < n; s++) best[s][s] = 0, walkDag(s, s, dag, 0, 0, best);
		Floyd lp(n, Floyd::NEG);
		for (int u = 0; u < n; u++)
			for (int v = 0; v < n; v++)
				if (dag[u][v] < INF) lp.addEdge(u, v, dag[u][v]);
		std::vector<int> topo(n);
		std::iota(topo.begin(), topo.end(), 0);
		lp.floydLongestPathDag(topo);
		for (int u = 0; u < n; u++)
			for (int v = 0; v < n; v++) CHECK_EQ(lp.edg[u][v], best[u][v]);
	}
	return report("floyd");
}
