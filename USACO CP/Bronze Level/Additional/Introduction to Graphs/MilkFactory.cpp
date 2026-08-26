// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=940

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("factory.in", "r", stdin);
    freopen("factory.out", "w", stdout);

    int N;
    cin >> N;

    vector<vector<int>> dir_node(N + 1);
    vector<bool> vis(N + 1, false);
    for (int i = 1; i < N; i++)
    {
        int st, en;
        cin >> st >> en;
        dir_node[st].emplace_back(en);
    }

    int mid_station = -1;
    for (int i = 1; i <= N; i++)
    {
        if (vis[i])
            continue;

        int st = i;
        vis[st] = true;

        stack<int> s;
        s.emplace(st);

        while (!s.empty())
        {
            int curr = s.top();
            s.pop();

            if (dir_node[curr].size() == 0)
                if ((mid_station != -1) && (mid_station != curr))
                {
                    mid_station = -1;
                    break;
                }
                else
                    mid_station = curr;

            for (int neighbor : dir_node[curr])
                if (!vis[neighbor])
                {
                    vis[neighbor] = true;
                    s.emplace(neighbor);
                }
        }
    }

    cout << mid_station << '\n';
    return 0;
}
