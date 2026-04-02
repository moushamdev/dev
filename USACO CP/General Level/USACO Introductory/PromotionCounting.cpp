// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=591

#include <bits/stdc++.h>
using namespace std;

constexpr int LEVELS(4);
pair<int, int> details[LEVELS];
int promotions[LEVELS - 1];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("promote.in", "r", stdin);
    freopen("promote.out", "w", stdout);

    for (int i = 0; i < LEVELS; i++)
        cin >> details[i].first >> details[i].second;

    for (int i = LEVELS - 1; i > 0; i--)
    {
        promotions[i] = details[i].second - details[i].first;
        if (i + 1 < LEVELS)
            promotions[i] += promotions[i + 1];
    }

    for (int i = 1; i < LEVELS; i++)
        cout << promotions[i] << '\n';

    return 0;
}
