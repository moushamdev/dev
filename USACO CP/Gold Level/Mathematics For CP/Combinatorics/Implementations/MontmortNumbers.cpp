#include <bits/stdc++.h>
using namespace std;

#define solution_DP

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, m;
    cin >> n >> m;

#ifdef solution_InclusionExclusion

    int D = 1 % m;
    for (int i = 1; i <= n; i++)
    {
        D = D * 1LL * i % m + (i % 2 ? -1 : 1);
        if (D < 0)
            D += m; // IMP: For modulo when we subtract make sure to handle negative modulo
        cout << D << (i == n ? '\n' : ' ');
    }

#endif

#ifdef solution_DP

int a = 1 % m, b = 0;
cout << 0 << (n == 1 ? '\n' : ' ');

for (int i = 2; i <= n; i++)
{
    int c = (i-1) * 1LL * (a + b) % m ;
    cout << c << (i == n ? '\n' : ' ');
    a = b;
    b = c;
}

#endif

    return 0;
}