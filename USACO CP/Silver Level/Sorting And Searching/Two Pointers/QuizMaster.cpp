// Problem Link: https://codeforces.com/contest/1777/problem/C

#include <bits/stdc++.h>
using namespace std;

#define MAX_LIM (int)1e5

vector<int> divisors[MAX_LIM + 1];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // DIVISOR SIEVE
    for (int i = 1; i <= MAX_LIM; i++)
        for (int d = i; d <= MAX_LIM; d += i)
            divisors[d].emplace_back(i);

    int t;
    cin >> t;

    while (t--)
    {
        int diff = INT_MAX;
        int n, m;
        cin >> n >> m;

        vector<int> smartness(n);
        for (int &s : smartness)
            cin >> s;
        sort(smartness.begin(), smartness.end());

        vector<int> check(m + 1);
        int l = 0, r = 0;
        int covered = 0;
        for (const int &d : divisors[smartness[l]])
            if (d <= m)
            {
                check[d]++;
                covered++;
            }

        if (covered == m)
            diff = min(diff, smartness[r] - smartness[l]);

        while (r < n - 1)
        {
            r++;

            for (const int &d : divisors[smartness[r]])
                if (d <= m)
                {
                    check[d]++;
                    if (check[d] == 1)
                        covered++;
                }
            while (l < r)
            {
                bool remove = true;
                for (const int &d : divisors[smartness[l]])
                    if (d <= m)
                        if (check[d] <= 1)
                        {
                            remove = false;
                            break;
                        }

                if (remove)
                {
                    for (const int &d : divisors[smartness[l]])
                        if (d <= m)
                            check[d]--;
                    l++;
                }
                else
                    break;
            }

            if (covered == m)
                diff = min(diff, smartness[r] - smartness[l]);
        }
        if (covered == m)
            diff = min(diff, smartness[r] - smartness[l]);

        cout << ((diff == INT_MAX) ? -1 : diff) << '\n';
    }

    return 0;
}
