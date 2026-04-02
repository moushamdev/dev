// Problem Link: https://cses.fi/problemset/task/1713

#include <bits/stdc++.h>
using namespace std;

#define solution_sieve

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    if (q < 1)
        return 0;

#ifdef solution_sqrt

    while (q--)
    {
        int x;
        cin >> x;

        int ans = 0;
        for (int i = 1; i * i <= x; i++)
        {
            if (!(x % i))
                ans += 2;
            if (i * i == x)
                ans--;
        }

        cout << ans << '\n';
    }

#endif

#ifdef solution_sieve

    // Given no. of queries q, follows q lines each with a number n, give its prime factorization
    // e.g. n = 24, output = 2 2 2 3

    // LPF
    static constexpr int MAXN((int)1e7 + 1);
    static int lpf[MAXN];
    []() -> void // static doesn't need capture
    {
        for (int i = 2; i < MAXN; i++)
        {
            if (lpf[i] == 0)
            {
                lpf[i] = i;
                for (long long j = 1LL * i * i; j < MAXN; j += i)
                    if (lpf[j] == 0)
                        lpf[j] = i;
            }
        }
    }();

    auto div_count = [](int n) -> void
    {
        int count = 1;
        while (n > 1)
        {
            int prime = lpf[n];
            int c = 0;
            while (n % prime == 0)
            {
                c++;
                n /= prime;
            }
            count *= c + 1;
        }
        cout << count << '\n';
    };

    while (q--)
    {
        int n;
        cin >> n;
        div_count(n);
    }

#endif

    return 0;
}
