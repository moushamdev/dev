#include <bits/stdc++.h>
using namespace std;

/*
If the graph is connected → valid MST.
If the graph is disconnected → it builds an MST only for the component containing src.
*/

class LazyPrim
{
public:
    struct Edge
    {
        int u, v, w;
    };

private:
    int n;
    vector<vector<pair<int, int>>> adj;
    static constexpr int INF{(int)1e9};

public:
    LazyPrim(int n) : n(n)
    {
        adj.resize(n);
    }

    void addEdge(int u, int v, int w)
    {
        adj[u].emplace_back(v, w);
        adj[v].emplace_back(u, w);
    }

    pair<long long, vector<Edge>> buildMST(int src = 0)
    {
        vector<bool> vis(n, false); // whether vertex is already taken in MST
        vector<int> par(n, -1);     // to reconstruct edges
        vector<int> key(n, INF);    // min. edge weight to connect this vertex

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq; // {key, vertex}

        key[src] = 0;
        pq.emplace(0, src);

        // To be returned
        long long totalWeight = 0;
        vector<Edge> mst;

        while (!pq.empty())
        {
            auto [currW, u] = pq.top();
            pq.pop();

            if (vis[u])
                continue;

            vis[u] = true;

            // If u is not the starting node, the edge par[u] -> u is part of MST and totalWeight taken into account
            if (par[u] != -1)
                mst.emplace_back(par[u], u, currW), totalWeight += currW;

            for (auto [v, w] : adj[u])
                if (!vis[v] && w < key[v])
                {
                    key[v] = w;
                    par[v] = u;
                    pq.emplace(key[v], v);
                }
        }

        return {totalWeight, mst};
    }
};

class EagerPrim
{
public:
    struct Edge
    {
        int u, v, w;
    };

private:
    int n;
    vector<vector<pair<int, int>>> adj;
    static constexpr int INF{(int)1e9};

public:
    EagerPrim(int n) : n(n)
    {
        adj.resize(n);
    }

    void addEdge(int u, int v, int w)
    {
        adj[u].emplace_back(v, w);
        adj[v].emplace_back(u, w);
    }

    pair<long long, vector<Edge>> buildMST(int src = 0)
    {
        vector<int> key(n, INF); // best known edge to connect vertex
        vector<int> par(n, -1);  // parent in MST
        vector<bool> vis(n);

        // set acts as min-heap priority_queue with decrease key and stores exactly one entry per unvisited vertex
        set<pair<int, int>> st; // {key, vertex} -> we wanna sort by key

        key[src] = 0;
        st.insert({0, src});

        long long totalWeight = 0;
        vector<Edge> mst;

        while (!st.empty())
        {
            // smallest key vertex (guaranteed fresh)
            auto [currW, u] = *st.begin();
            st.erase(st.begin());

            // u is now permanently added to MST
            vis[u] = true;
            totalWeight += currW;

            // add the chosen edge (skip for source)
            if (par[u] != -1)
                mst.emplace_back(par[u], u, currW);

            // relax all edges going out of u
            for (auto [v, w] : adj[u])
            {
                // only consider vertices not yet in MST, and only if this edge improves connection
                if (!vis[v] && w < key[v])
                {
                    if (key[v] != INF)
                        st.erase({key[v], v});

                    key[v] = w;
                    par[v] = u;

                    st.insert({key[v], v});
                }
            }
        }

        return {totalWeight, mst};
    }
};
