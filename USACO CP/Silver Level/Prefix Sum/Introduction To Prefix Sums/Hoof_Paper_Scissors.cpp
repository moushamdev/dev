// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=691

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("hps.in", "r", stdin);
    freopen("hps.out", "w", stdout);

    int N;
    cin >> N;

    vector<char> fj(N);
    int total_H = 0, total_P = 0, total_S = 0;
    for (char &c : fj)
    {
        cin >> c;

        if (c == 'H')
            total_H++;
        else if (c == 'P')
            total_P++;
        else
            total_S++;
    }

    int pref_H = 0, pref_P = 0, pref_S = 0;
    int res = 0;
    for (int i = 0; i < N; i++)
    {
        char c = fj[i];
        if (c == 'H')
            pref_H++;
        else if (c == 'P')
            pref_P++;
        else
            pref_S++;

        int suffix_H = total_H - pref_H, suffix_P = total_P - pref_P, suffix_S = total_S - pref_S;
        res = max({res, pref_H + suffix_P, pref_H + suffix_S,
                   pref_P + suffix_H, pref_P + suffix_S,
                   pref_S + suffix_H, pref_S + suffix_P});
    }

    cout << res << '\n';
    return 0;
}
