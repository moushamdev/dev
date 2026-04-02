// Problem Links: https://cses.fi/problemset/task/1675

#include <bits/stdc++.h>
using namespace std;

#define solution_prims

#define IMP "IMPOSSIBLE\n"

#ifdef solution_kruskal

constexpr int INF(1e9);

struct DSU
{
private:
    vector<int> par, rank;

public:
    DSU(int n)
    {
        par.resize(n);
        iota(par.begin(), par.end(), 0);
        rank.assign(n, 0);
    }

    int find(int x)
    {
        while (x != par[x])
        {
            par[x] = par[par[x]];
            x = par[x];
        }

        return x;
    }

    bool unite(int a, int b) // add a to b
    {
        a = find(a), b = find(b);

        if (a == b)
            return false;

        if (rank[a] > rank[b])
            swap(a, b);

        par[a] = par[b];
        if (rank[a] == rank[b])
            rank[a]++;
        return true;
    }

    bool same(int a, int b) { return find(a) == find(b); }
};

vector<tuple<int, int, int>> edges;

long long kruskal(int n)
{
    sort(edges.begin(), edges.end());

    DSU dsu(n);
    long long total = 0;
    int used = 0; // IMP: TRACK NO. OF EDGES

    for (const auto &e : edges)
        if (dsu.unite(get<1>(e), get<2>(e)))
            total += get<0>(e), used++;

    if (used != n - 1)
        return -1;

    return total;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    while (m--)
    {
        int a, b, c;
        cin >> a >> b >> c;
        a--, b--;

        edges.emplace_back(c, a, b);
    }

    long long ans = kruskal(n);
    if (ans == -1)
        cout << IMP; // IMP SILLY MISTAKE: operator ?: can be used only if both sides of : has same datatype
    else
        cout << ans << '\n';

    return 0;
}

#endif

#ifdef solution_prims

vector<vector<pair<int, int>>> neighbors;

long long prim(const int n)
{
    long long min_cost = 0;

    vector<bool> vis(n);
    vector<long long> dist(n, numeric_limits<long long>().max()); // dist[v] = min. edge cost to connect v tp MST
    dist[0] = 0;                                                  // selected source to start prim from

    priority_queue<pair<long long, int>> q; // max-heap storing => (-cost, vertex) => We can use greater<> to simply have +cost via min-heap
    q.emplace(0, 0);

    int added = 0; // no. of vertices added to MST
    while (added < n)
    {
        if (q.empty())
            return -1;

        auto [curr_cost, v] = q.top();
        q.pop();
        curr_cost *= -1; // convert negated cost to real cost

        if (dist[v] < curr_cost)
            continue;

        added++;
        vis[v] = true;
        min_cost += curr_cost;

        for (auto &[next, n_cost] : neighbors[v])
            if (!vis[next] && n_cost < dist[next])
            {
                dist[next] = n_cost;
                q.emplace(-n_cost, next);
            }
    }

    return min_cost;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    neighbors.resize(n);

    while (m--)
    {
        int a, b, c;
        cin >> a >> b >> c;
        neighbors[--a].emplace_back(--b, c);
        neighbors[b].emplace_back(a, c);
    }

    long long min_cost = prim(n);
    if (min_cost == -1)
        cout << IMP;
    else
        cout << min_cost << '\n';

    return 0;
}

/*
1. numeric_limits<long long>().max() is same as LLONG_MAX
*/

#endif
