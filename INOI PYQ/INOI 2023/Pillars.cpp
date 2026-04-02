// Problem Link: https://www.codechef.com/practice/course/zco-inoi-problems/INOIPRAC/problems/INOI2302

#include <bits/stdc++.h>
using namespace std;

// HEAVY LIGHT DECOMPOSITION, SEGMENT TREE WITH LAZY PROPAGATION

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> ancient_bridges(n);
    for (int i = 0, end = n - 1; i < end; i++)
    {
        int u, v;
        cin >> u >> v;

        ancient_bridges[--u].emplace_back(--v);
        ancient_bridges[v].emplace_back(u);
    }

    vector<vector<pair<int, int>>> ad_hoc_bridge(n); // ad_hoc_bridge[u] has all joining v, height
    for (int i = 0, end = m - (n - 1); i < end; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;

        ad_hoc_bridge[--u].emplace_back(--v, w);
        ad_hoc_bridge[v].emplace_back(u, w);
    }

    int q;
    cin >> q;

    // No new bridge to be built
    if (q == 0)
    {

    }

    return 0;
}
