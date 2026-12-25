// Problem Link: https://cses.fi/problemset/task/1682

#include <bits/stdc++.h>
using namespace std;

int A, B;

bool dfs(const int &n, const vector<vector<int>> &adj_list)
{
    stack<int> st;
    st.emplace(1);
    vector<bool> vis(n + 1);
    vis[1] = true;

    while (!st.empty())
    {
        int u = st.top();
        st.pop();

        for (const int &v : adj_list[u])
            if (!vis[v])
            {
                st.emplace(v);
                vis[v] = true;
            }
    }

    for (int i = 1; i <= n; i++)
        if (vis[i] == true)
        {
            A = i;
            if (A && B)
                return false;
        }
        else if (vis[i] == false)
        {
            B = i;
            if (A && B)
                return false;
        }

    A = 0, B = 0;
    return true;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n + 1);
    vector<vector<int>> rev_adj(n + 1);

    for (int i = 0; i < m; i++)
    {
        int a, b;
        cin >> a >> b;
        adj[a].emplace_back(b);
        rev_adj[b].emplace_back(a);
    }

    if (dfs(n, rev_adj))
        if (dfs(n, adj))
            cout << "YES\n";
        else
            cout << "NO\n"
                 << A << ' ' << B << '\n';
    else
        cout << "NO\n"
             << B << ' ' << A << '\n';

    return 0;
}
