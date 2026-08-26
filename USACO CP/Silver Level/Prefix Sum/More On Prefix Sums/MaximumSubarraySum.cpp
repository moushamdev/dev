// Problem Link: https://cses.fi/problemset/task/1643

#include <bits/stdc++.h>
using namespace std;

#define KADANE

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    long long prev = 0;
    long long sub = LLONG_MIN;

#ifdef KADANE

    while (n--)
    {
        int x;
        cin >> x;

        prev = max(prev + x, 1LL * x);
        sub = max(sub, prev);
    }

#endif

#ifdef MIN_PRE

    long long min_pre = 0;
    while (n--)
    {
        int x;
        cin >> x;

        min_pre = min(min_pre, prev);
        prev = prev + x;

        sub = max(sub, prev - min_pre);
    }

#endif

    cout << sub << '\n';
    return 0;
}
