// Problem Link: https://cses.fi/problemset/task/1666

#include <bits/stdc++.h>
using namespace std;

void dfs(const vector<vector<int>> &adj_list, vector<bool> &vis, int root) // 0-indexed
{
    if (!vis[root])
    {
        vis[root] = true;

        for (int neighbor : adj_list[root])
            dfs(adj_list, vis, neighbor);
    }
}

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj_list(n);
    vector<bool> vis(n);
    while (m--)
    {
        int a, b;
        cin >> a >> b;

        adj_list[a - 1].emplace_back(b - 1);
        adj_list[b - 1].emplace_back(a - 1);
    }

    vector<int> roots;
    for (int i = 0; i < n; i++)
        if (!vis[i])
            dfs(adj_list, vis, i), roots.emplace_back(i + 1);

    int ct = roots.size();
    cout << ct - 1 << '\n';
    for (int i = 0; i < ct - 1; i++)
        cout << roots[i] << ' ' << roots[i + 1] << '\n';

    return 0;
}
