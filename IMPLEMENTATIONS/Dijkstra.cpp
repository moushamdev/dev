#include <bits/stdc++.h>
using namespace std;

/*
1. Priority queue has dist, node
2. If d > dist[u] then redundant => skip
3. Relax distance if possible and emplace in priority_queue for all neighbors
*/

vector<int> dijsktra(int src, const vector<vector<pair<int, int>>> &adj)
{
    const int INF = 1e9;
    const int len = adj.size();

    vector<int> dist(len, INF);

    dist[src] = 0;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.emplace(0, src);

    while (!pq.empty())
    {
        auto [d, u] = pq.top();
        pq.pop();

        if (d > dist[u])
            continue;

        for (auto [v, w] : adj[u])
            if (dist[u] + w < dist[v])
            {
                dist[v] = dist[u] + w;
                pq.emplace(dist[v], v);
            }
    }

    return dist;
}
