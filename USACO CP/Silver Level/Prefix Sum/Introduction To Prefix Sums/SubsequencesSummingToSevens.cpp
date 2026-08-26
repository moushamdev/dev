// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=595

#include <bits/stdc++.h>
using namespace std;

#define CONG_MOD 7

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("div7.in", "r", stdin);
    freopen("div7.out", "w", stdout);

    int N;
    cin >> N;

    int modulo[CONG_MOD]{0, -1, -1, -1, -1, -1, -1};
    int i = 1;
    int sz = 0;
    long long pref = 0;
    while (N--)
    {
        int id;
        cin >> id;

        pref += id;
        pref %= CONG_MOD;
        if (modulo[pref] != -1)
            sz = max(sz, i - modulo[pref]);
        else
            modulo[pref] = i;

        i++;
    }

    cout << sz << '\n';
    return 0;
}
