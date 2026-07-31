// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=915

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("herding.in", "r", stdin);
    freopen("herding.out", "w", stdout);

    int cows[3];
    cin >> cows[0] >> cows[1] >> cows[2];
    sort(cows, cows + 3);

    int min_ct, max_ct;

    if ((cows[1] - cows[0] == 1) && (cows[2] - cows[1] == 1))
        min_ct = 0, max_ct = 0;
    else if (cows[1] - cows[0] == 2)
        min_ct = 1, max_ct = cows[2] - cows[1] - 1;
    else if (cows[2] - cows[1] == 2)
        min_ct = 1, max_ct = cows[1] - cows[0] - 1;
    else
        min_ct = 2, max_ct = max(cows[2] - cows[1] - 1, cows[1] - cows[0] - 1);

    cout << min_ct << '\n' << max_ct << '\n';
    return 0;
}
