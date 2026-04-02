// Problem Link: https://cses.fi/problemset/task/1668

#include <bits/stdc++.h>
using namespace std;

// General Rule of Thumb: DFS when you need structure not distance, BFS when you need level/distance

int main()
{
    ios::sync_with_stdio(0), cin.tie(0);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n);
    while (m--)
    {
        int a, b;
        cin >> a >> b;
        a--, b--;
        adj[a].emplace_back(b), adj[b].emplace_back(a);
    }

    vector<bool> vis(n), grp(n);
    queue<int> q;

    for (int i = 0; i < n; i++)
        if (!vis[i])
        {
            q.emplace(i);
            vis[i] = true;
            grp[i] = false;

            while (!q.empty())
            {
                int v = q.front();
                q.pop();

                for (int frnd : adj[v])
                {
                    if (!vis[frnd])
                        vis[frnd] = true, grp[frnd] = !grp[v], q.emplace(frnd);
                    else if (grp[frnd] == grp[v])
                    {
                        cout << "IMPOSSIBLE\n";
                        return 0;
                    }
                }
            }
        }

    for (int i = 0; i < n; i++)
        cout << (grp[i] ? 2 : 1) << (i == n-1 ? '\n' : ' ');
}
