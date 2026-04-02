// Problem Link: https://codeforces.com/contest/2195/problem/E

#include <bits/stdc++.h>
using namespace std;

void euler_tour(const vector<vector<int>> &adj, vector<int> &tin, vector<int> &tout, int &timer, int root = 1)
{
    if (root == 0)
        return;

    tin[root] = timer;

    for (int i = 1; i < 3; i++)
    {
        timer++;
        euler_tour(adj, tin, tout, timer, adj[root][i]);
        timer++;
    }

    tout[root] = timer;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--)
    {
        int timer = 0;

        int n;
        cin >> n;

        vector<vector<int>> adj(n + 1, vector<int>(3, 0)); // par, left, right
        vector<int> tin(n + 1, 0), tout(n + 1, 0);

        for (int i = 1; i <= n; i++)
        {
            int l, r;
            cin >> l >> r;

            adj[l][0] = adj[r][0] = i;
            adj[i][1] = l, adj[i][2] = r;
        }

        euler_tour(adj, tin, tout, timer);

        for (int k = 1; k <= n; k++)
        {
            int time = tout[k] - tin[k];

            int par = adj[k][0];
            while (par != 0)
            {
                time += tout[par] - tin[par];
                par = adj[par][0];
            }

            cout << time + 1 << (k == n ? '\n' : ' ');
        }
    }

    return 0;
}
