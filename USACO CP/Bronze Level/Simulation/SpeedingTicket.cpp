// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=568

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("speeding.in", "r", stdin);
    freopen("speeding.out", "w", stdout);

    int N, M;
    cin >> N >> M;

    vector<pair<int, int>> allowed(N), bessie(M);
    for (int i = 0; i < N; i++)
    {
        cin >> allowed[i].first >> allowed[i].second;
        if (i > 0)
            allowed[i].first += allowed[i - 1].first;
    }
    for (auto &[l, s] : bessie)
        cin >> l >> s;

    int curr = 0, curr_dist = 0;
    int max_d = 0;
    for (int i = 0; i < M; i++)
    {
        curr_dist += bessie[i].first;

        do
        {
            if (bessie[i].second > allowed[curr].second)
                max_d = max(max_d, bessie[i].second - allowed[curr].second);
            if (curr < N && curr_dist >= allowed[curr].first)
                curr++;
        } while (curr < N && curr_dist >= allowed[curr].first);
    }

    cout << max_d << '\n';
    return 0;
}
