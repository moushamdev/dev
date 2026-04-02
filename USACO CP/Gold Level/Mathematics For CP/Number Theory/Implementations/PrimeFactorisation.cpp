#include <bits/stdc++.h>
using namespace std;

#define solution_multiple

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

#ifdef solution_single

    // Given a number n, give its prime factorization
    // e.g. n = 24, output = 2 2 2 3

    int n;
    cin >> n;
    if (n < 0)
    {
        cout << "-1 ";
        n = -n;
    }
    if (n == 2 || n == 3 || n == 1 || n == 0)
    {
        cout << n;
        return 0;
    }
    vector<int> prime_factors;

    for (int i = 2; i * i <= n; i++)
    {
        while (!(n % i))
        {
            prime_factors.emplace_back(i);
            n /= i;
        }
    }
    if (n > 1)
        prime_factors.emplace_back(n);

    for (size_t i = 0, n = prime_factors.size(); i < n; i++)
        cout << prime_factors[i] << (i == n - 1 ? '\n' : ' ');

#endif

#ifdef solution_multiple

    // Given no. of queries q, follows q lines each with a number n, give its prime factorization
    // e.g. n = 24, output = 2 2 2 3

    // LPF

    int q;
    cin >> q;

    if (q < 1)
        return 0;

    static constexpr int MAXN((int)1e7 + 1);
    static int lpf[MAXN];
    []() -> void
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

    auto prime_factorize = [](int n) -> void
    {
        vector<int> prime_factors;

        while (n > 1)
        {
            prime_factors.emplace_back(lpf[n]);
            n /= lpf[n];
        }

        for (size_t i = 0; i < prime_factors.size(); i++)
            cout << prime_factors[i] << (i == prime_factors.size() - 1 ? '\n' : ' ');
    };

    while (q--)
    {
        int n;
        cin >> n;
        if (n <= 1)
            cout << "Input should be natural number greater than 1";
        else
            prime_factorize(n);
    }

#endif

    return 0;
}
