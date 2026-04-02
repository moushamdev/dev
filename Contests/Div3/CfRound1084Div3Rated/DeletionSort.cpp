// Problem Link: https://codeforces.com/contest/2200/problem/B

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--)
    {
        int n;
        cin >> n;

        bool non_decreasing = true;
        int prev = 0;
        for (int i = 0; i < n; i++)
        {
            int ai;
            cin >> ai;

            if (ai < prev)
                non_decreasing = false;
            
            prev = ai;
        }

        if (non_decreasing)
            cout << n << '\n';
        else
            cout << 1 << '\n';
    }

    return 0;
}
