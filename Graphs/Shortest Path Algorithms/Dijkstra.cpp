#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define sz(x) (int)x.size()
#define lOO 0x3f3f3f3f3f3f3f3f
///////////////////////////////////////////////////////////
// nodes are 1 .. n, edges hold (cost, node)
int n, m, source, target;
vector<vector<pair<int, int >>>edge;
long long Dijkstra()
{
    // an out of range source or target has no path
    if (source < 1 || source > n || target < 1 || target > n) return -1;

    vector<ll>distant(n + 1, lOO);// distant with initial value INF 
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>>q;
    distant[source] = 0;
    q.push({ distant[source],source });
    while (!q.empty())
    {
        int v = q.top().second;
        ll c = q.top().first;
        q.pop();
        // an old, already improved entry: skip it before using its value
        if (distant[v] != c)
            continue;
        if (v == target)
            return distant[v];
        for (auto I : edge[v])
        {
            int u = I.second, uc = I.first;
            if (distant[u] > distant[v] + uc)
            {
                distant[u] = distant[v] + uc;
                q.push({ distant[u],u });
            }
        }
    }
    return -1; // if source can't reaches to target 
}
