#include "check.h"
#include "../Graphs/Shortest Path Algorithms/Dijkstra2D.cpp"

// reference: the same grid, own dijkstra, 4 directions
static ll refGrid(int n, int m, const std::vector<std::vector<int>> &g, int sr, int sc, int tr, int tc) {
	std::vector<std::vector<ll>> d(n, std::vector<ll>(m, LLONG_MAX));
	d[sr][sc] = 0;
	std::priority_queue<std::pair<ll, std::pair<int, int>>, std::vector<std::pair<ll, std::pair<int, int>>>, std::greater<>> pq;
	pq.push({0, {sr, sc}});
	int dx[] = {0, 0, 1, -1}, dy[] = {1, -1, 0, 0};
	while (!pq.empty()) {
		auto [c, p] = pq.top();
		pq.pop();
		if (c != d[p.first][p.second]) continue;
		for (int k = 0; k < 4; k++) {
			int x = p.first + dx[k], y = p.second + dy[k];
			if (x < 0 || x >= n || y < 0 || y >= m) continue;
			if (d[x][y] > c + g[x][y]) {
				d[x][y] = c + g[x][y];
				pq.push({d[x][y], {x, y}});
			}
		}
	}
	return d[tr][tc] == LLONG_MAX ? -1 : d[tr][tc];
}

int main() {
	for (int iter = 0; iter < 40; iter++) {
		n = rnd(1, 6);
		m = rnd(1, 6);
		grid.assign(n, std::vector<int>(m));
		for (auto &row : grid)
			for (auto &x : row) x = rnd(0, 9);
		for (int a = 0; a < n; a++)
			for (int b = 0; b < m; b++)
				for (int c = 0; c < n; c++)
					for (int d = 0; d < m; d++)
						CHECK_EQ(dijkstra(a, b, c, d), refGrid(n, m, grid, a, b, c, d));
	}
	return report("dijkstra2d");
}
