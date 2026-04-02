// Problem Link: https://cses.fi/problemset/task/1680

#include <bits/stdc++.h>
using namespace std;

#define solution_LongestPathFrom1ToN

#ifdef solution_LongestPathFrom1ToN

#define IMP "IMPOSSIBLE\n"

// Primary variables
int n, m;
vector<vector<int>> adj;

// Kahn's variables
vector<int> indegree;
vector<int> topo; // topological order of nodes

// Variables for computing dist
vector<int> dist; // dist[v] = max. no. of cities on a path ending at v
vector<int> par;  // par[v] = previous city on the longest path ending at v -> Used for reconstruction of the route

// We use dynamic programming where dp[v] = length of the longest path ending at node v,
// dp[v] = max (dp[u] + 1) for all u for which there exists a directed edge from u to v

// We need topological sort to iterate upon so that while calculating any v we surely have solved all its correspondancies
void kahn()
{
    queue<int> q;

    for (int i = 0; i < n; i++)
        if (indegree[i] == 0)
            q.emplace(i);

    while (!q.empty())
    {
        int u = q.front();
        q.pop();

        topo.emplace_back(u);

        for (int v : adj[u])
        {
            indegree[v]--;
            if (indegree[v] == 0)
                q.emplace(v);
        }
    }
}

void compute(int src = 0)
{

    dist.assign(n, INT_MIN);
    par.assign(n, -1);

    dist[src] = 1;

    // relax edges in topological order
    for (int u : topo)
        if (dist[u] > 0)
            for (int v : adj[u])
                if (dist[u] + 1 > dist[v])
                {
                    dist[v] = dist[u] + 1;
                    par[v] = u;
                }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;

    adj.resize(n);
    indegree.resize(n);
    topo.reserve(n);

    while (m--)
    {
        int a, b;
        cin >> a >> b;

        adj[--a].emplace_back(--b);
        indegree[b]++;
    }

        kahn();
    compute();

    if (dist[n-1] < 0)
    {
        cout << IMP;
        return 0; // NOTE: non-zero return codes are for runtime failures, not valid answers
    }

    cout << dist[n-1] << '\n';

    vector<int> route;
    int cur = n-1;
    while (cur != -1)
    {
        route.emplace_back(cur);
        cur = par[cur];
    }

    for (size_t i = route.size() - 1; i > 0; i--)
        cout << route[i] + 1 << ' ';
    cout << route[0] + 1 << '\n';

    return 0;
}

#endif

#ifdef solution_LongestPathAllOver

int n, m;

vector<vector<int>> adj;
vector<int> vis;
vector<int> child;

int dfs(int src)
{
    vis[src] = 1;
    child[src] = -1;
    for (int neighbor : adj[src])
    {
        if (vis[neighbor] == -1)
            dfs(neighbor);

        if (vis[src] < vis[neighbor] + 1)
        {
            vis[src] = vis[neighbor] + 1;
            child[src] = neighbor;
        }
    }

    return vis[src];
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;

    adj.resize(n);
    vis.assign(n, -1);
    child.resize(n);

    while (m--)
    {
        int a, b;
        cin >> a >> b;
        adj[a - 1].emplace_back(b - 1);
    }

    int best = -1;
    int start;
    for (int i = 0; i < n; i++)
        if (vis[i] == -1)
        {
            int val = dfs(i);
            if (best < val)
                start = i, best = val;
        }

    cout << best << '\n';
    while (true)
    {
        cout << start;
        start = child[start];
        if (start == -1)
        {
            cout << '\n';
            break;
        }
        cout << ' ';
    }

    return 0;
}

/*
1. Using tie (C++11 +)
*/

#endif
