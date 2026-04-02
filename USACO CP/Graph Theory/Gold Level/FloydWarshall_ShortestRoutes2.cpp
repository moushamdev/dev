// Problem Link: https://cses.fi/problemset/task/1672

#include <bits/stdc++.h>
using namespace std;

constexpr int INVALID(-1);
constexpr long long INF(1e18); // IMP NOTE: Better to use this over LLONG_MAX, as then LLONG_MAX + LLONG_MAX can be avoided although we anyway avoid it by condition check, but still better to use INF

int n;
vector<vector<long long>> dist; // adj[u] = {v, w} means there exists edge from u to v with weight w

inline void FloydWarshall()
{
    // IMP NOTE: dist between node i and i (self distance) = 0
    for (int i = 0; i < n; i++)
        dist[i][i] = 0;

    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            if (dist[i][k] != INF)
                for (int j = i + 1; j < n; j++) // IMP: In general direceted graphs, we need j = 0, but for undireceted graph dist[i][j] = dist[j][i] i.e. symmetric, so we just compute the upper triangle (from j = i + 1)
                    if (dist[k][j] != INF)
                    {
                        long long new_dist = dist[i][k] + dist[k][j];

                        if (new_dist < dist[i][j])
                            dist[j][i] = dist[i][j] = new_dist;
                    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, q;
    cin >> n >> m >> q;

    dist.assign(n, vector<long long>(n, INF));

    while (m--)
    {
        int a, b, c;
        cin >> a >> b >> c;
        a--, b--;

        // IMP NOTE: Take min. dist edge
        dist[a][b] = min(dist[a][b], (long long)c);
        dist[b][a] = min(dist[b][a], (long long)c);
    }

    FloydWarshall();

    while (q--)
    {
        int a, b;
        cin >> a >> b;
        a--, b--;

        long long cur = dist[a][b];
        cout << (cur == INF ? -1 : cur) << '\n';
    }

    return 0;
}
