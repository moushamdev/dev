// Problem Link: https://codeforces.com/contest/816/problem/B

#include <bits/stdc++.h>
using namespace std;

#define TEMP 2e5

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k, q;
    cin >> n >> k >> q;

    vector<int> diff_array(TEMP + 2);
    for (int i = 0; i < n; i++)
    {
        int l, r;
        cin >> l >> r;

        diff_array[l]++;
        diff_array[r + 1]--;
    }

    vector<int> admissible(TEMP + 1);
    int pref = 0;
    for (int i = 1, end = TEMP + 1; i < end; i++)
    {
        pref += diff_array[i];
        admissible[i] = admissible[i - 1];
        if (pref >= k)
            admissible[i]++;
    }

    while (q--)
    {
        int a, b;
        cin >> a >> b;

        cout << admissible[b] - admissible[a - 1] << '\n';
    }

    return 0;
}
