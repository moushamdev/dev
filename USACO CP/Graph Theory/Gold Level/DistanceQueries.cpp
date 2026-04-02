// Problem Link: https://cses.fi/problemset/task/1135

#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;

class LCA
{
private:
    int n, LOG = 0;
    vector<vector<int>> up; // up[v][j] = 2^j-th ancestor of node v
    vector<int> depth;      // depth[v] = depth of node v from the root

private:
    inline void dfs(int v, int p, const vector<vector<int>> &adj)
    {
        up[v][0] = p;

        for (int u : adj[v])
            if (u != p)
            {
                depth[u] = depth[v] + 1;
                dfs(u, v, adj);
            }
    }

    inline int jump(int v, int k)
    {
        for (int j = 0; j < LOG; j++)
            if (k & (1 << j))
            {
                v = up[v][j];
                if (v == -1)
                    break;
            }

        return v;
    }

    inline int lca(int a, int b)
    {
        if (depth[a] < depth[b])
            swap(a, b);

        a = jump(a, depth[a] - depth[b]);

        if (a == b) return a;

        for (int j = LOG - 1; j >= 0; j--)
            if (up[a][j] != up[b][j])
            {
                a = up[a][j];
                b = up[b][j];
            }

        return up[a][0];
    }

public:
    LCA(int n) : n(n)
    {
        while ((1 << LOG) <= n)
            LOG++;

        up.assign(n, vector<int>(LOG, -1));
        depth.assign(n, 0);
    }

    inline void build(const vector<vector<int>> &adj, int root = 0)
    {
        dfs(root, -1, adj);

        for (int j = 1; j < LOG; j++)
            for (int v = 0; v < n; v++)
            {
                int p = up[v][j-1];
                up[v][j] = (p == -1 ? -1 : up[p][j-1]);
            }
    }

    inline int dist(int a, int b) { return depth[a] + depth[b] - (depth[lca(a, b)] << 1); }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    adj.resize(n);
    for (int i = 1; i < n; i++)
    {
        int a, b;
        cin >> a >> b;

        adj[--a].emplace_back(--b);
        adj[b].emplace_back(a);
    }

    LCA res(n);
    res.build(adj);

    while (q--)
    {
        int a, b;
        cin >> a >> b;
        --a, --b;
        
        cout << res.dist(a, b) << '\n';
    }

    return 0;
}
