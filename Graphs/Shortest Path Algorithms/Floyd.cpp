#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define sz(x) (int)x.size()
#define lOO 0x3f3f3f3f3f3f3f3f
///////////////////////////////////////////////////////////
// Floyd-Warshall family, all O(N^3).
//
// Every variant runs on the same n x n matrix, but each one needs its own
// value for "no edge" and for the diagonal, so the matrix is built with the
// pair that variant expects:
//
//   variant                     no edge    diagonal
//   floydMinCost                INF        0
//   floydWithPath               INF        0
//   floydTransitiveClosure      0          1
//   floydMinMax (bottleneck)    INF        0
//   floydMaxMin (widest)        0          INF
//   floydLongestPathDag         NEG        0
//
struct Floyd
{
	static constexpr ll INF = 0x3f3f3f3f3f3f3f3f;
	static constexpr ll NEG = -(1LL << 60);

	int n;
	ll noEdge;                      // value of edg[u][v] when there is no edge u -> v
	vector<vector<ll>> edg;
	vector<vector<int>> nxt;        // next hop on the path, -1 when there is none

	Floyd(int n, ll noEdge) : n(n), noEdge(noEdge),
		edg(n, vector<ll>(n, noEdge)), nxt(n, vector<int>(n, -1)) {}

	// keep the cheapest of the parallel edges; noEdge means "no edge yet"
	void addEdge(int u, int v, ll w) {
		if (edg[u][v] == noEdge || w < edg[u][v]) edg[u][v] = w, nxt[u][v] = v;
	}
	void setDiagonal(ll val) { for (int i = 0; i < n; i++) edg[i][i] = val; }

	// 1) All pairs shortest path (min cost)
	void floydMinCost()
	{
		setDiagonal(0);
		for (int k = 0; k < n; k++)
			for (int u = 0; u < n; u++)
			{
				if (edg[u][k] == noEdge) continue;
				for (int v = 0; v < n; v++)
				{
					if (edg[k][v] == noEdge) continue;
					edg[u][v] = min(edg[u][v], edg[u][k] + edg[k][v]);
				}
			}
	}
	/////////////////////////////////////////////////////////////////////

	// 2) All pairs shortest path and the path itself (needs noEdge = INF)
	void floydWithPath()
	{
		setDiagonal(0);
		for (int i = 0; i < n; i++) nxt[i][i] = i;
		for (int k = 0; k < n; k++)
			for (int u = 0; u < n; u++)
			{
				if (u == k || edg[u][k] == noEdge) continue;
				for (int v = 0; v < n; v++)
				{
					if (v == k || edg[k][v] == noEdge) continue;
					if (edg[u][k] + edg[k][v] < edg[u][v])
					{
						edg[u][v] = edg[u][k] + edg[k][v];
						nxt[u][v] = nxt[u][k];
					}
				}
			}
	}
	void printPath(int source, int target)
	{
		if (edg[source][target] == noEdge)
		{
			cout << "No path from " << source << " to " << target << '\n';
			return;
		}
		cout << edg[source][target] << " : " << source;
		for (int cur = source; cur != target; )
		{
			cur = nxt[cur][target];
			cout << ' ' << cur;
		}
		cout << '\n';
	}
	/////////////////////////////////////////////////////////////////////

	// 3) Transitive closure (needs noEdge = 0, edges added with weight 1)
	void floydTransitiveClosure()
	{
		setDiagonal(1);
		for (int k = 0; k < n; k++)
			for (int u = 0; u < n; u++)
			{
				if (!edg[u][k]) continue;
				for (int v = 0; v < n; v++)
					if (edg[k][v]) edg[u][v] = 1;
			}
	}
	/////////////////////////////////////////////////////////////////////

	// 4) MinMax cost (bottleneck path): the path whose heaviest edge is as light as possible
	//    (needs noEdge = INF)
	void floydMinMax()
	{
		setDiagonal(0);
		for (int k = 0; k < n; k++)
			for (int u = 0; u < n; u++)
				for (int v = 0; v < n; v++)
					edg[u][v] = min(edg[u][v], max(edg[u][k], edg[k][v]));
	}
	/////////////////////////////////////////////////////////////////////

	// 5) MaxMin (widest path): the path whose lightest edge is as heavy as possible
	//    (needs noEdge = 0)
	void floydMaxMin()
	{
		setDiagonal(INF);
		for (int k = 0; k < n; k++)
			for (int u = 0; u < n; u++)
				for (int v = 0; v < n; v++)
					edg[u][v] = max(edg[u][v], min(edg[u][k], edg[k][v]));
	}
	/////////////////////////////////////////////////////////////////////

	// 6) Longest path in a DAG (max cost)
	//    k must be visited in topological order, otherwise the recurrence is wrong.
	//    (needs noEdge = NEG)
	void floydLongestPathDag(const vector<int>& topoOrder)
	{
		setDiagonal(0);
		for (int k : topoOrder)
			for (int u = 0; u < n; u++)
			{
				if (edg[u][k] == noEdge) continue;
				for (int v = 0; v < n; v++)
				{
					if (edg[k][v] == noEdge) continue;
					edg[u][v] = max(edg[u][v], edg[u][k] + edg[k][v]);
				}
			}
	}
	/////////////////////////////////////////////////////////////////////
};
