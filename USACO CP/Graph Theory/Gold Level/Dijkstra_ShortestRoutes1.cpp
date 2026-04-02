// Problem Link: https://cses.fi/problemset/task/1671

#include <bits/stdc++.h>
using namespace std;

constexpr long long INF(1e18);

int n;
vector<vector<pair<int, int>>> adj;

vector<long long> dijkstra(int src = 0)
{
    vector<long long> dist(n, INF);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;

    dist[src] = 0;
    pq.emplace(0, src); // Sort based on distance so distance, node and not vice versa

    while (!pq.empty())
    {
        auto [d, u] = pq.top();
        pq.pop();

        if (d > dist[u])
            continue; // For outdates entries

        for (auto [v, w] : adj[u])
            if (dist[u] + w < dist[v])
                dist[v] = dist[u] + w, pq.emplace(dist[v], v);
    }

    return dist;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m;
    cin >> n >> m;

    adj.resize(n);

    while (m--)
    {
        int a, b, c;
        cin >> a >> b >> c;

        adj[--a].emplace_back(--b, c);
    }

    vector<long long> res = dijkstra();
    for (size_t i = 0; i < n; i++)
        cout << res[i] << " \n"[i == n - 1];

    return 0;
}
