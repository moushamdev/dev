// Problem Link: https://cses.fi/problemset/task/1617

#include <bits/stdc++.h>
using namespace std;

constexpr int M((int)1e9 + 7);
constexpr int B(2);

inline int binExp(int base, int exp, int m = M)
{
    int res = 1;

    while (exp > 0)
    {
        if (exp & 1)
            res = res * 1LL * base % m;
        base = base * 1LL * base % m;

        exp >>= 1;
    }

    return res;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    cout << binExp(B, n);

    return 0;
}
