#include <bits/stdc++.h>
using namespace std;

/*
If the graph is connected → you get a valid MST with exactly n-1 edges.
If the graph is disconnected → Kruskal builds a minimum spanning forest (MSF).
    mst.size() < n-1
    totalWeight is the sum of MSTs of all connected components.
    No need for a source node; it naturally spans all components.
*/

struct DSU
{
private:
    vector<int> parent, rankv;

public:
    DSU(int n)
    {
        parent.resize(n);
        rankv.assign(n, 0); // Initially there are no edges so height 0, when there are 2 nodes, we have height 1 and so on.... If we start with 1 then all calcs will just egt up by +1 no other change or benefit
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x)
    {
        if (parent[x] != x)
            parent[x] = find(parent[x]);

        return parent[x];
    }

    // In kruskal we need to knwo if in same component or not so we have return type bool
    bool unite(int a, int b)
    {
        a = find(a), b = find(b);
        if (a == b)
            return false;

        if (rankv[a] < rankv[b])
            swap(a, b);

        parent[b] = a;
        if (rankv[a] == rankv[b])
            rankv[a]++;
        return true;
    }
};

class Kruskal
{
public:
    struct Edge
    {
        int u, v, w;
        bool operator<(const Edge &other) const { return w < other.w; }
    };

private:
    int n;              // no. of vertices
    vector<Edge> edges; // list of all edges

public:
    Kruskal(int n) : n(n) {};

    void addEdge(int u, int v, int w)
    {
        edges.emplace_back(u, v, w); // For aggregates, C++ does direct member-wise initialization order
    }

    pair<long long, vector<Edge>> buildMST() // Returns: total weight of MST and list of edges included in MST
    {
        sort(edges.begin(), edges.end()); // works as bool operator< is defined based on just w and not u or v

        DSU dsu(n);
        long long totalWeight = 0;
        vector<Edge> mst;

        for (const Edge &e : edges)
            if (dsu.unite(e.u, e.v))
            {
                totalWeight += e.w;
                mst.emplace_back(e);
            }

        return {totalWeight, mst};
    }
};
