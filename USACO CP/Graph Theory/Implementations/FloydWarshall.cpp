#include <bits/stdc++.h>
using namespace std;

class FloydWarshall
{
private:
    static constexpr long long INF((long long)4e18);

    int n; // no. of nodes in the graph

    // dist[i][j] is the shortest distance between i and j
    vector<vector<long long>> dist;

    // nxt vector for path reconstruction
    // next[i][j] = you are at node i wanna go to j then next node should be nxt[i][j] -> Gets updated after each level of k
    vector<vector<int>> nxt;

public:
    // constructor
    inline FloydWarshall(int n) : n(n) // member initializer list
    {
        dist.assign(n, vector<long long>(n, INF)); // make distance of all nodes from each other to be INF
        nxt.assign(n, vector<int>(n, -1));         // make all next to have -1

        // to self
        for (int i = 0; i < n; i++)
        {
            dist[i][i] = 0;
            nxt[i][i] = i;
        }
    }

    // This depicts the base case of the DP -> shortest path from u to v using 0 intermediate nodes
    // Add edges to make the dist adjacency matrix
    inline void addEdge(int u, int v, long long w) // u to v directed edge fo weight w
    {
        if (w < dist[u][v])
        {
            dist[u][v] = w;
            nxt[u][v] = v; // You are at u wanna go to v so next nod eis v itself
        }
    }

    // Helper for undirected edge
    inline void addUndirectedEdge(int u, int v, long long w)
    {
        addEdge(u, v, w);
        addEdge(v, u, w);
    }

    // k loop = allowed intermediate nodes are {0 ... k}
    // dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]) -> No need the state of loop as we are handling it in the loop itself Bottom-Up
    inline void run()
    {
        for (int k = 0; k < n; k++) // k < n-1 is not the end, but k < n is; as k loop doesn't mean using that many vertices but till that vertex so since we can use (n-1)th vertex too as intermediate so k < n is the true end
            for (int i = 0; i < n; i++)
            {
                // If i to k is unreachable then anyways we can't change i to j
                if (dist[i][k] == INF)
                    continue;

                for (int j = 0; j < n; j++) // IMP: In general direceted graphs, we need j = 0, but for undireceted graph dist[i][j] = dist[j][i] i.e. symmetric, so we just compute the upper triangle (from j = i + 1)
                {
                    if (dist[k][j] == INF)
                        continue;

                    long long nd = dist[i][k] + dist[k][j];

                    if (nd < dist[i][j])
                    {
                        dist[i][j] = nd;
                        nxt[i][j] = nxt[i][k];
                    }
                }
            }
    }

    // As per definition of negative cycle itself, if dist[i][i] < 0 after FW then there exists negative cycle
    inline bool hasNegativeCycle() const // const means doesn't edit any of the member variables -> makes sense only for member functions, illegal in normal functions
    {
        for (int i = 0; i < n; i++)
            if (dist[i][i] < 0)
                return true;

        return false;
    }

    // Get shortest distance from u to v
    inline long long getDist(int u, int v) const { return dist[u][v]; }

    // reconstruct shortest path u -> v
    // return empty vector if no path
    inline vector<int> getPath(int u, int v) const
    {
        if (nxt[u][v] == -1)
            return {}; // returning empty vector by {}

        vector<int> path;
        int curr = u;
        while (curr != v)
        {
            path.emplace_back(curr);
            curr = nxt[curr][v];
        }
        path.emplace_back(v); // At end insert the last vertex v too as loop inserts only till curr != v

        return path;
    }
};
