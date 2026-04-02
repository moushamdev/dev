// Problem Link: https://cses.fi/problemset/task/1688

#include <bits/stdc++.h>
using namespace std;

#define EulerTourRMQ

#ifdef binaryLiftingWithDepth

class LCA
{
private:
    int n, LOG;
    // Both vectors are 1-indexed
    vector<vector<int>> up; // up[v][j] = 2^j-th ancestor of node v
    vector<int> depth;      // depth[v] = depth of node v from the root

private:
    void dfs(int v, int p, const vector<vector<int>> &adj)
    {
        up[v][0] = p;

        for (int u : adj[v])
            if (u != p)
            {
                depth[u] = depth[v] + 1;
                dfs(u, v, adj);
            }
    }

    int jump(int v, int k)
    {
        for (int j = 0; j < LOG; j++) // start from 1 as 0 is done already in up[v][0] = p and < LOG as if <= LOG then 2^LOG jump (out of bounds) -> 2^LOG > n unlike ceil which gives >= n
            if (k & (1 << j))
            {
                v = up[v][j];
                if (v == -1)
                    break;
            }

        return v;
    }

public:
    LCA(int n) : n(n)
    {
        LOG = 0;
        while ((1 << LOG) <= n)
            LOG++;

        up.assign(n + 1, vector<int>(LOG, -1));
        depth.assign(n + 1, 0);
    }

    void build(const vector<vector<int>> &adj, int root = 1)
    {
        dfs(root, -1, adj);

        for (int j = 1; j < LOG; j++)
            for (int v = 1; v <= n; v++)
            {
                int p = up[v][j - 1];
                up[v][j] = (p == -1 ? -1 : up[p][j - 1]);
            }
    }

    int lca(int a, int b)
    {
        if (depth[a] < depth[b])
            swap(a, b); // ensure a is deeper

        a = jump(a, depth[a] - depth[b]); // equalize depths
        if (a == b)
            return a;

        // Reverse iteration as we want the kargest possible jump at every step without crossing the LCA
        for (int j = LOG - 1; j >= 0; j--)
            if (up[a][j] != up[b][j])
            {
                a = up[a][j];
                b = up[b][j];
            }

        return up[a][0]; // parent of a is LCA (as LCA is common so at the end up[a][j] == up[b][j] so it never goes to LCA but just before it)
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<vector<int>> adj(n + 1);
    for (int i = 2; i <= n; i++)
    {
        int p;
        cin >> p;

        adj[p].emplace_back(i);
        adj[i].emplace_back(p);
    }

    LCA lca_solver(n);
    lca_solver.build(adj, 1);

    while (q--)
    {
        int a, b;
        cin >> a >> b;

        cout << lca_solver.lca(a, b) << '\n';
    }

    return 0;
}

#endif

#ifdef binaryLiftingEulerTour

class LCA
{
private:
    int n, LOG = 0, timer = 0;
    vector<vector<int>> up; // binary lifting table
    vector<int> tin, tout;

private:
    void dfs(int v, int p, const vector<vector<int>> &adj)
    {
        tin[v] = timer++;
        up[v][0] = p;

        // build binary lifting values for node v
        for (int j = 1; j <= LOG; j++)
            if (up[v][j - 1] != -1)
                up[v][j] = up[up[v][j - 1]][j - 1];

        for (int u : adj[v])
            if (u != p)
                dfs(u, v, adj);

        tout[v] = timer;
    }

    // checks if a is ancestor of b using Euler tour times
    bool is_ancestor(int a, int b) { return tin[a] <= tin[b] && tout[b] <= tout[a]; }

public:
    LCA(int n) : n(n), LOG((int)ceil(log2(n))), up(n + 1, vector<int>(LOG + 1, -1)), tin(n + 1, 0), tout(n + 1, 0) {}

    void build(const vector<vector<int>> &adj, int root = 1)
    {
        dfs(root, -1, adj);
    }

    int lca(int a, int b)
    {
        if (is_ancestor(a, b))
            return a;
        if (is_ancestor(b, a))
            return b;

        for (int j = LOG; j >= 0; j--)
            // If jumping does not cross into ancestor of b it is safe
            if (up[a][j] != -1 && !is_ancestor(up[a][j], b))
                a = up[a][j];

        return up[a][0];
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<vector<int>> adj(n + 1);
    for (int i = 2; i <= n; i++)
    {
        int p;
        cin >> p;

        adj[p].emplace_back(i);
        adj[i].emplace_back(p);
    }

    LCA lca_solver(n);
    lca_solver.build(adj, 1);

    while (q--)
    {
        int a, b;
        cin >> a >> b;

        cout << lca_solver.lca(a, b) << '\n';
    }

    return 0;
}

#endif

#ifdef tarjansOfflineAlgo

/*
CORE IDEA:
    During DFS:
        1. When a node u is entered, mark it visited
        2. Recursively process children
        3. After finishing a child v, union v into u in DSU (fa[v] = u)
        4. For any query (u, x): if x has already been visited, then LCA(u, x) = find(x) in DSU
*/

const int MAXN((int)2e5 + 1);

bool vis[MAXN]; // vis[v] = true if v has been visited in DFS
int lca[MAXN];  // lca[i] = answer to i-th query
int fa[MAXN];   // DSU parent array -> par stands for parnet array of tree, but DSU has fa i.e. father

vector<pair<int, int>> adj[MAXN];   // In this question adj[u][i].second is not essential but in many tarjan code we need it as for edge weight or id (id uniquely identiifies an edge)
vector<pair<int, int>> query[MAXN]; // query[u] = list of queries that involve node u -> each elt is {v, query_id}

/*
CLAIM: lca[id] = find[v]
find(v) is guaranteed to be the LCA of u and v

INVARIANT: At any moment during DFS, for every node x, find(x) = deepest ancestor of x whose DFS subtree has been completely processed
*/
int find(int u) { return (fa[u] == u) ? u : fa[u] = find(fa[u]); } // Path compression happens as we do fa[u] = find(fa[u]) not simple return

// Tarjan DFS
void tarjan(int u)
{
    vis[u] = true; // mark node as visited

    for (auto [v, _] : adj[u]) // Conventionally people use _ (normal variable, not C++ keyword) to show that I don't care abt the value
        if (!vis[v])
        {
            tarjan(v);
            // fa is updates to true parent only after the whole subtree processed so whenever we are at any node, then if there exists some query involving the node, then the node along with it is visited and its fa is from what we entered the branch where we got the curr_node so gives correct ans
            fa[v] = u;
        }

    for (auto [v, id] : query[u])
        if (vis[v])
            lca[id] = find(v);
}

int main()
{
    int n, m;
    cin >> n >> m;

    iota(fa, fa + n + 1, 0);

    for (int i = 2; i <= n; i++)
    {
        int p;
        cin >> p;

        adj[i].emplace_back(p, 0);
        adj[p].emplace_back(i, 0);
    }

    for (int i = 0; i < m; i++)
    {
        int a, b;
        cin >> a >> b;

        query[a].emplace_back(b, i);
        query[b].emplace_back(a, i);
    }

    tarjan(1);

    for (int i = 0; i < m; i++)
        cout << lca[i] << '\n';

    return 0;
}

#endif

#ifdef EulerTourRMQ

class LCA
{
private:
    int n;
    vector<vector<int>> adj;

    // LCA(u, v) is node with min. depth in euler[first[u] ... first[v]]
    vector<int> euler; // euler[i] = node number visited at step i of euler tour -> each node inserted after every of its child finishes i.e. same node may exist multiple times
    vector<int> depth; // depth[v] = depth of node v from root
    vector<int> first; // first[v] = index in `euler` where node v appears for the FIRST time
    // Euler tour is the DFS walk, we are at vertex u and then walk through its subtree, and back and then somehow reach vertex v thus the shallowest (lowest depth) node is LCA

    vector<vector<int>> st; // st[k][i] = node no. with min. depth in the range euler[i ... i + 2^k - 1]
    vector<int> lg; // lg[i] = floor(log2(i)) -> Used to quickly compute largest power of 2 that fits inside a query range

private:
    void dfs(int u, int p)
    {
        first[u] = (int)euler.size();
        euler.emplace_back(u); // First insert

        for (int v : adj[u])
            if (v != p)
            {
                depth[v] = depth[u] + 1;
                dfs(v, u);
                euler.emplace_back(u); // Again insert
            }
    }

    int rmq(int l, int r) // Query range: [l, r]
    {
        int len = r - l + 1;
        int j = lg[len]; // largest power such that 2^j <= len

        int a = st[j][l]; // Min. depth node in range [l, l + 2^j - 1]
        int b = st[j][r - (1 << j) + 1]; // Min. depth node in range [r - 2^j + 1, r]

        return (depth[a] < depth[b] ? a : b);
    }

public:
    LCA(int n) : n(n), adj(n + 1), depth(n + 1), first(n + 1) {}

    void add_edge(int u, int v)
    {
        adj[u].emplace_back(v);
        adj[v].emplace_back(u);
    }

    void build(int root = 1)
    {
        dfs(root, -1);
        int m = (int)euler.size();

        lg.resize(m + 1);
        lg[1] = 0;
        for (int i = 2; i <= m; i++)
            lg[i] = lg[i >> 1] + 1;

        st.assign(lg[m] + 1, vector<int>(m));

        // Base case: intervals of length 1
        for (int i = 0; i < m; i++)
            st[0][i] = euler[i];

        // Build higher levels
        for (int j = 1; j <= lg[m]; j++)
            for (int i = 0; i + (1 << j) <= m; i++)
            {
                int left = st[j - 1][i];
                int right = st[j - 1][i + (1 << (j - 1))];

                st[j][i] = (depth[left] < depth[right] ? left : right);
            }
    }

    int lca(int u, int v)
    {
        int L = first[u];
        int R = first[v];

        if (L > R) swap(L, R);

        return rmq(L, R);
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    LCA solver(n);

    for (int i = 2; i <= n; i++)
    {
        int p;
        cin >> p;
        solver.add_edge(p, i);
    }

    solver.build(1);

    while (q--)
    {
        int a, b;
        cin >> a >> b;
        
        cout << solver.lca(a, b) << '\n';
    }

    return 0;
}

#endif
