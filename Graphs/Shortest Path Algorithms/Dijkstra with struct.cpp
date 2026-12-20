#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define sz(x) (int)x.size()
#define all(x) x.begin(), x.end()
#define mem(arr, value) memset(arr, value, sizeof(arr))
#define oo 0x3f3f3f3f3f3f3f3f
///////////////////////////////////////////////////////////

// min-heap entry: the node and the cost we reached it with
struct edge{
    int to;
    ll w;
    edge(int to, ll w) : to(to), w(w) {}
    bool operator < (const edge&e) const {
        return w>e.w;
    }

};

int n;                          // number of nodes, set by initGraph()
vector<vector<edge>>adj;
void initGraph(int nodes) { n = nodes; adj.assign(n, {}); }
void addEdge(int u, int v, ll w) { adj[u].push_back(edge(v, w)); }

ll dijkstra(int s,int d)
{
    vector<ll>dis(n,oo);
    dis[s]=0;
    priority_queue<edge>q;
    q.push(edge(s,0));
    while(!q.empty()){
        edge par=q.top();
        q.pop();
        // an old, already improved entry: skip it before using its value
        if(par.w>dis[par.to])continue;
        for(auto it:adj[par.to])
        {
            if(dis[it.to]>dis[par.to]+it.w)
            {
                dis[it.to]=dis[par.to]+it.w;
                q.push(edge(it.to,dis[it.to]));
            }
        }
    }
    return dis[d]==oo?-1:dis[d];
}
