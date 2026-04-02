// Problem Link: https://cses.fi/problemset/task/1679

#include <bits/stdc++.h>
using namespace std;

#define solution_kahnAlgo

#ifdef solution_DFS

#define IMP "IMPOSSIBLE\n"

vector<int> top_sort;
vector<vector<int>> adj;
vector<bool> vis;

void dfs(int src)
{
    stack<pair<int, bool>> st; // node, state -> state = 0 means processing, 1 means popping
    st.emplace(src, 0);
    vis[src] = true;

    while (!st.empty())
    {
        auto &[v, state] = st.top();

        if (state)
        {
            top_sort.emplace_back(v);
            st.pop();
        }
        else
        {
            state = 1;
            for (int next : adj[v])
                if (!vis[next])
                    st.emplace(next, 0), vis[next] = true;
        }
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    adj.resize(n);
    top_sort.reserve(n);
    vis.resize(n);

    while (m--)
    {
        int u, v;
        cin >> u >> v;
        u--, v--;

        adj[u].emplace_back(v);
    }

    for (int i = 0; i < n; i++)
        if (!vis[i])
            dfs(i);

    reverse(top_sort.begin(), top_sort.end());

    vector<int> ind(n);
    for (int i = 0; i < n; i++)
        ind[top_sort[i]] = i;

    // Check validity of top_sort -> check if all graph conditions (from adj) work true in the top_sort
    bool valid = true;
    for (int i = 0; i < n; i++)
        for (int j : adj[i])
            if (ind[j] <= ind[i])
            {
                valid = false;
                goto answer;
            }

answer:; // NOTE SYNTAX: Null label for goto

    if (valid)
        for (int i = 0; i < n; i++)
            cout << top_sort[i] + 1 << " \n"[i == n - 1];
    else
        cout << IMP;

    return 0;
}

#endif

#ifdef solution_optimizedDFS

// Instead of checking at end if topological sort is correct, we can stop dfs once we detect cycle

#define IMP "IMPOSSIBLE\n"

vector<int> top_sort;
vector<vector<int>> adj;
vector<int> states; // 0 = unvisited, 1 = visiting, 2 = done
bool has_cycle = false;

void dfs(int src)
{
    stack<pair<int, bool>> st;
    st.emplace(src, 0);
    states[src] = 1;

    while (!st.empty())
    {
        auto &[v, state] = st.top();

        if (state)
        {
            states[v] = 2;
            top_sort.emplace_back(v);
            st.pop();
        }
        else
        {
            state = 1;
            for (int next : adj[v])
            {
                if (states[next] == 0)
                {
                    states[next] = 1;
                    st.emplace(next, 0);
                }
                else if (states[next] == 1)
                {
                    has_cycle = true;
                    return;
                }
            }
        }
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    adj.resize(n);
    top_sort.reserve(n);
    states.assign(n, 0);

    while (m--)
    {
        int u, v;
        cin >> u >> v;
        --u, --v;

        adj[u].emplace_back(v);
    }

    for (int i = 0; i < n && !has_cycle; i++)
        if (states[i] == 0)
            dfs(i);

    if (has_cycle)
    {
        cout << IMP;
        return 0;
    }

    reverse(top_sort.begin(), top_sort.end());

    for (int i = 0; i < n; i++)
        cout << top_sort[i] + 1 << " \n"[i == n - 1];

    return 0;
}

#endif

#ifdef solution_kahnAlgo

// CYCLE DETECTION USING KAHN'S: If cycle exists, at a certain point, we have all of the next vertices indegree > 0 thus the order array at end has size < no. of elements to be sorted thus cycle exists
// NOTE: Kahn's algorithm can only detect presence of cycle and not find it

// We can also use Kahn's algorithm to extract the lexicographically min. topological sort
// In general Kahn's we use queue and randomly take into account any of the current 0 indegree vertex, but for lexicographically min. topological sort we need to maintain min element so we can use priority_queue (use greater<>)

#define IMP "IMPOSSIBLE\n"

vector<int> top_sort;
vector<vector<int>> adj;
vector<bool> vis;

bool kahn(int n)
{
    vector<int> in_degree(n);
    for (const auto &nodes : adj)
        for (int node : nodes)
            in_degree[node]++;

    queue<int> q;
    for (int i = 0; i < n; i++)
        if (in_degree[i] == 0)
            q.emplace(i);

    top_sort.reserve(n);
    while (!q.empty())
    {
        int curr = q.front();
        q.pop();

        top_sort.emplace_back(curr);
        for (int next : adj[curr])
            if (--in_degree[next] == 0)
                q.emplace(next);
    }

    return top_sort.size() == static_cast<size_t>(n); // NOTE: Better to cast to size_t (unsigned type) before comparison -> static_cast is professional and explicit but C-style casting: (size_t)n; can also be used
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    adj.resize(n);
    while (m--)
    {
        int a, b;
        cin >> a >> b;
        adj[a - 1].emplace_back(b - 1);
    }

    if (kahn(n))
        for (int i = 0; i < n; i++)
            cout << top_sort[i] + 1 << " \n"[i == n - 1];
    else
        cout << IMP;

    return 0;
}

#endif
