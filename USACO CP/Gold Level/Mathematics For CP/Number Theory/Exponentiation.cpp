// Problem Link: https://cses.fi/problemset/task/1095

#include <bits/stdc++.h>
using namespace std;

constexpr int M((int)1e9 + 7);

int binaryExp(int a, int b)
{
    int ans = 1;
    while (b)
    {
        if (b & 1)
            ans = (ans * 1LL * a) % M;
        a = (a * 1LL * a) % M;
        b >>= 1;
    }
    return ans;
}

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n;
    cin >> n;

    while (n--)
    {
        int a, b;
        cin >> a >> b;
        cout << binaryExp(a, b) << '\n';
    }
}
