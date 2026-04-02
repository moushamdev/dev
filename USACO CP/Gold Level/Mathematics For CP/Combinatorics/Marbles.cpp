#include <bits/stdc++.h>
using namespace std;

long long comb(int a, int b)
{
    if (b > a - b)
        b = a - b;
    long long ret = 1;
    for (int i = 0; i < b; i++)
        ret = ret * (a-i) / (i+1);
    return ret;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--)
    {
        int n, k;
        cin >> n >> k;

        cout << comb(n-1, k-1) << '\n';
    }

    return 0;
}
