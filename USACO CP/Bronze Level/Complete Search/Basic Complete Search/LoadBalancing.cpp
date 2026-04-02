// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=617

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // freopen("balancing.in", "r", stdin);
    // freopen("balancing.out", "r", stdout);

    int N, B;
    cin >> N >> B;

    vector<int> pos_x(N), pos_y(N);
    vector<pair<int, int>> pos(N);
    for (int i = 0; i < N; i++)
    {
        cin >> pos_x[i] >> pos_y[i];
        pos[i] = {pos_x[i], pos_y[i]};
    }
    sort(pos_x.begin(), pos_x.end());
    sort(pos_y.begin(), pos_y.end());

    return 0;
}
