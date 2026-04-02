#include <bits/stdc++.h>
using namespace std;

int id(int x, int y, int multiplier)
{
    return x * multiplier + y;
}

vector<int> adjacency_matrix(int N, int M, int invalid_wt = 0) // no. of vertices, no. of edges -> undirected graph (considering 0-indexed)
{
    vector<int> graph(N * N, invalid_wt);

    while (M--)
    {
        int v1, v2, w;
        cin >> v1 >> v2 >> w;
        graph[id(v1, v2, N)] = w;
        graph[id(v2, v1, N)] = w;
    }

    return graph;
}

bool adjacency_matrix_connection(int i, int j, vector<int> &graph, int invalid_wt, int graph_multiplier)
{
    return graph[id(i, j, graph_multiplier)] != invalid_wt;
}

vector<vector<pair<int, int>>> adjacency_list(int n, int m)
{
    vector<vector<pair<int, int>>> graph(n);

    while (m--)
    {
        int v1, v2, w;
        cin >> v1 >> v2 >> w;
        graph[v1].emplace_back(v2, w);
        graph[v2].emplace_back(v1, w);
    }

    return graph;
}

bool adjacency_list_connected(int i, int j, vector<vector<pair<int, int>>> &graph, int invalid_wt)
{
    for (auto elt : graph[i])
        if (elt.first == j)
            return true;
    return false;
}
