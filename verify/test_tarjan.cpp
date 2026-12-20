#include "check.h"
#include "../Graphs/Miscellaneous Graphs/Tarjan.cpp"

int main() {
	for (int iter = 0; iter < 60; iter++) {
		int nodes = rnd(1, 8);
		int edges = rnd(0, 12);
		std::vector<std::pair<int, int>> es;
		for (int i = 0; i < edges; i++) es.push_back({rnd(1, nodes), rnd(1, nodes)});

		std::stringstream in;
		in << nodes << ' ' << edges;
		for (auto &[a, b] : es) in << ' ' << a << ' ' << b;
		std::cin.rdbuf(in.rdbuf());
		solve();

		// reference: mutual reachability = same SCC
		std::vector<std::vector<char>> reach(nodes + 1, std::vector<char>(nodes + 1, 0));
		for (auto &[a, b] : es) reach[a][b] = 1;
		for (int k = 1; k <= nodes; k++)
			for (int u = 1; u <= nodes; u++)
				for (int v = 1; v <= nodes; v++)
					if (reach[u][k] && reach[k][v]) reach[u][v] = 1;

		// every node appears in exactly one component
		std::vector<int> seen(nodes + 1, 0);
		for (auto &c : comps)
			for (int x : c) {
				CHECK(x >= 1 && x <= nodes);
				seen[x]++;
			}
		for (int i = 1; i <= nodes; i++) CHECK_EQ(seen[i], 1);

		for (int u = 1; u <= nodes; u++)
			for (int v = 1; v <= nodes; v++) {
				bool sameScc = u == v || (reach[u][v] && reach[v][u]);
				CHECK_EQ(comp[u] == comp[v], sameScc);
			}
	}
	return report("tarjan");
}
