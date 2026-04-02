// Problem Link: https://cses.fi/problemset/task/1667

#include <bits/stdc++.h>
using namespace std;

#define IMP "IMPOSSIBLE\n"

vector<vector<int>> adj; // 0-indexed

pair<int, vector<int>> shortest_path(int from, int to, int len)
{
    vector<int> res(len);

    vector<int> vis(len);
    queue<pair<int, int>> q;

    q.emplace(from, 1); // not asking for dist so not 0, instead 1 as it is askin for no. of computers involved in the process
    vis[from] = true;

    while (!q.empty())
    {
        auto [v, d] = q.front();
        q.pop();

        for (int neighbor : adj[v])
            if (!vis[neighbor])
            {
                vis[neighbor] = true;
                q.emplace(neighbor, d + 1);

                res[neighbor] = v;

                if (neighbor == to)
                    return {d + 1, res};
            }
    }

    return {-1, {}};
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
        a--, b--;
        adj[a].emplace_back(b);
        adj[b].emplace_back(a);
    }

    auto [k, vec] = shortest_path(0, n - 1, n);
    if (k == -1)
        cout << IMP;
    else
    {
        cout << k << '\n';
        int elt = n - 1;
        vector<int> res;
        res.reserve(k);
        while (elt != 0)
        {
            res.emplace_back(elt + 1);
            elt = vec[elt];
        }
        res.emplace_back(1);

        for (int i = k - 1; i >= 0; i--)
            cout << res[i] << " \n"[i == 0];
    }

    return 0;
}
