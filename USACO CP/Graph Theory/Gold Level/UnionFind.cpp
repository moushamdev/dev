// Problem Link: https://judge.yosupo.jp/problem/unionfind

#include <bits/stdc++.h>
using namespace std;

// IMP: EVEN WHILE IMPLEMENTING ON UNDIRECETED GRAPH WE CAN USE SAME TEMPLATE AS NORMAL DSU AS parent ARRAY IS JUST FOR THE DATA STRUCTURE IMPLICIT NOT RELEVANT TO GRAPH

struct DSU
{
private:
    vector<int> par, sz; // 0-indexed

public:
    DSU(int len = 0) : par(len), sz(len, 1)
    {
        iota(par.begin(), par.end(), 0);
    }

    inline int find(int x)
    {
        int root = x;
        while (root != par[root])
        {
            par[root] = par[par[root]];
            root = par[root];
        }

        return root;
    }

    inline bool unite(int u, int v)
    {
        u = find(u);
        v = find(v);

        if (u == v)
            return false;

        if (sz[u] > sz[v])
            swap(u, v);

        par[u] = v;
        sz[v] += sz[u];

        return true;
    }

    inline bool connected(int u, int v) { return find(u) == find(v); }
};

int main()
{
    iostream::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    DSU graph(N);

    while (Q--)
    {
        bool t;
        int u, v;
        cin >> t >> u >> v;

        if (t)
            cout << graph.connected(u, v) << '\n';
        else
            graph.unite(u, v);
    }

    return 0;
}
