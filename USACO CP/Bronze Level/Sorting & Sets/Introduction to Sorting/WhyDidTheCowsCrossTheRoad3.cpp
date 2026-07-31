// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=713

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("cowqueue.in", "r", stdin);
    freopen("cowqueue.out", "w", stdout);

    int N;
    cin >> N;

    vector<pair<int, int>> cows(N);
    for (auto &cow : cows)
        cin >> cow.first >> cow.second;
    sort(cows.begin(), cows.end());

    int time = 0;
    for (const auto &[tin, t] : cows)
    {
        time = max(time, tin);
        time += t;
    }
    cout << time << '\n';
    return 0;
}
