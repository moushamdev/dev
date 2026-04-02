#include <bits/stdc++.h>
using namespace std;

/*
1. Self distance
2. Weight of edge put in distance
3. Level wise loop -> level (new vertex allowed), i, j (j start form 0 for general/directed but from i + 1for undirected due to symmtery -> fo undireceted then do dist[i][j] = dist[j][i] = ...)
*/

vector<vector<long long>> floydWarshall(const vector<vector<pair<int, int>>> &adj)
{
    int len = adj.size();
    const int INF = 1e18;

    vector<vector<long long>> dist(len, vector<long long>(len, INF));

    for (int i = 0; i < len; i++)
        dist[i][i] = 0;

    for (int i = 0; i < len; i++)
        for (auto [v, w] : adj[i])
            dist[i][v] = min(dist[i][v], (long long)w);

    for (int k = 0; k < len; k++)
        for (int i = 0; i < len; i++)
            if (dist[i][k] != INF)
                for (int j = 0; j < len; j++)
                    if (dist[k][j] != INF)
                        dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);

    return dist;
}
