#include <bits/stdc++.h>
using namespace std;

class CentroidDecomposition
{
private:
    int n;                   // no. of nodes
    vector<vector<int>> adj; // adj list of original tree

    vector<int> subtree;         // subtree[v] = size of sutree of v
    vector<bool> removed;        // removed[v] = true if v already chosen as centroid
    vector<int> parent_centroid; // parent_centroid[v] = parent of v in centroid tree

    // Computes subtree sizes ignoring already remved nodes, returns subtree size of v
    int dfs_size(int v, int p)
    {
        subtree[v] = 1;

        for (int u : adj[v])
            if (u != p && !removed[u])
                subtree[v] += dfs_size(u, v);

        return subtree[v];
    }

    // finds centroid of current component and returns centroid node
    int find_centroid(int v, int p, int total)
    {
        for (int u : adj[v])
            if (u != p && !removed[u])
                if (subtree[u] > (total >> 1))
                    return find_centroid(u, v, total);

        return v;
    }

    void build(int v, int p)
    {
        int total = dfs_size(v, -1);
        int centroid = find_centroid(v, -1, total);

        parent_centroid[centroid] = p;
        removed[centroid] = true;

        for (int u : adj[centroid])
            if (!removed[u])
                build(u, centroid);
    }

public:
    CentroidDecomposition(const vector<vector<int>> &graph)
        : n(graph.size()),
          adj(graph),
          subtree(n),
          removed(n, false),
          parent_centroid(n, -1)
    {
        build(0, -1);
    }

    int get_parent_centroid(int v) { return parent_centroid[v]; }
};
