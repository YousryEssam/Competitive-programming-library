#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define sz(x) (int)x.size()
#define lOO 0x3f3f3f3f3f3f3f3f
// the first DIRS moves are the 4 orthogonal ones, the rest are the diagonals
int dx[] = { 0 , 0 , 1,-1 ,-1 ,1 ,-1 , 1 };
int dy[] = { 1 ,-1 , 0, 0 ,-1 ,1 , 1 ,-1 };
const int DIRS = 4;
///////////////////////////////////////////////////////////
//Dijkstra  2D
int n, m;
vector<vector<int>>grid;
bool valid(int a, int b) { return a >= 0 && a < n && b >= 0 && b < m; }
ll dijkstra(int sr, int sc, int tr, int tc) {
    vector<vector<ll>>dis(n, vector<ll>(m, lOO));
    priority_queue<pair<ll, pair<int, int>>, vector<pair<ll, pair<int, int>>>,
        greater<pair<ll, pair<int, int>>>>edge;
    dis[sr][sc] = 0;
    edge.push({ dis[sr][sc], {sr,sc} });
    int i, j;
    while (!edge.empty())
    {
        pair<ll, pair<int, int>>root = edge.top();
        edge.pop();
        i = root.second.first, j = root.second.second;
        // an old, already improved entry: skip it before using its value
        if (root.first != dis[i][j]) continue;
        if (i == tr && j == tc) return root.first;
        for (int ndx = 0; ndx < DIRS; ndx++)
        {
            if (valid(i + dx[ndx], j + dy[ndx]))
            {
                int x = i + dx[ndx], y = j + dy[ndx];
                if (dis[x][y] > root.first + grid[x][y])
                {
                    dis[x][y] = root.first + grid[x][y];
                    edge.push({ dis[x][y],{x,y} });
                }
            }
        }
    }
    return -1; // target is unreachable
}
