#include <bits/stdc++.h>
using namespace std;

/*
*/

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;

    vector<vector<int>> adj_list(N + 1); // 1-indexed
    while (M--)
    {
        int x, y;
        cin >> x >> y;
        adj_list[x].emplace_back(y);
    }

    return 0;
}