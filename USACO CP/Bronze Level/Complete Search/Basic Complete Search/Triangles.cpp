// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=1011

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("triangles.in", "r", stdin);
    freopen("triangles.out", "w", stdout);

    int N;
    cin >> N;

    vector<pair<int, int>> x(N), y(N);
    for (int i = 0; i < N; i++)
    {
        cin >> x[i].first >> x[i].second;
        y[i].first = x[i].second;
        y[i].second = x[i].first;
    }

    sort(x.begin(), x.end());
    sort(y.begin(), y.end());

    int res = 0;
    for (int i = 0; i < N; i++)
        for (int j = i + 1; j < N && x[j].first == x[i].first; j++)
        {
            // case i
            auto ub = prev(upper_bound(y.begin(), y.end(), x[i].second,
                                       [](int val, const pair<int, int> &elt)
                                       { return val < elt.first; }));
            auto lb = lower_bound(y.begin(), y.end(), x[i].second,
                                  [](const pair<int, int> &elt, int val)
                                  { return elt.first < val; });
            res = max(res, abs(x[i].second - x[j].second) * max(abs((lb->second) - (x[i].first)), abs((ub->second) - (x[i].first))));

            // case j
            ub = prev(upper_bound(y.begin(), y.end(), x[j].second,
                                       [](int val, const pair<int, int> &elt)
                                       { return val < elt.first; }));
            lb = lower_bound(y.begin(), y.end(), x[j].second,
                                  [](const pair<int, int> &elt, int val)
                                  { return elt.first < val; });
            res = max(res, abs(x[i].second - x[j].second) * max(abs((lb->second) - (x[j].first)), abs((ub->second) - (x[j].first))));
        }

    cout << res << '\n';
    return 0;
}
