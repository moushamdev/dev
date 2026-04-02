// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=917

#include <bits/stdc++.h>
using namespace std;

constexpr int UPPER_LIM(1000), LOWER_LIM(0);

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("traffic.in", "r", stdin);
    freopen("traffic.out", "w", stdout);

    int N;
    cin >> N;

    vector<tuple<string, int, int>> data(N);
    for (int i = 0; i < N; i++)
        cin >> get<0>(data[i]) >> get<1>(data[i]) >> get<2>(data[i]);

    int exit_l = LOWER_LIM, exit_r = UPPER_LIM;
    for (auto it = data.begin(); it != data.end(); it++)
    {
        auto [mode, l, r] = *it;

        if (mode == "on")
        {
            exit_l += l;
            exit_r += r;
        }
        else if (mode == "off")
        {
            exit_l -= r;
            exit_r -= l;
        }
        else
        {
            exit_l = max(exit_l, l);
            exit_r = min(exit_r, r);
        }
    }

    int enter_l = exit_l, enter_r = exit_r;
    for (auto it = data.rbegin(); it != data.rend(); it++)
    {
        auto [mode, l, r] = *it;

        if (mode == "on")
        {
            enter_l -= r;
            enter_r -= l;
        }
        else if (mode == "off")
        {
            enter_l += l;
            enter_r += r;
        }
        else
        {
            enter_l = max(enter_l, l);
            enter_r = min(enter_r, r);
        }
    }

    cout << max(enter_l, 0) << ' ' << enter_r << '\n';
    cout << max(exit_l, 0) << ' ' << exit_r << '\n';

    return 0;
}
