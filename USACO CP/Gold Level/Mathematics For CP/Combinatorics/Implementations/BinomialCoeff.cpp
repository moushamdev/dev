// Problem Link: https://cses.fi/problemset/task/1079

#include <bits/stdc++.h>
using namespace std;

#define solution_factorial

#ifdef solution_PascalsTriangleRecursion

// nCk mod p using naive recursion
int binomial(int n, int k, int p)
{
    if (k == 0 || k == n)
    {
        return 1;
    }
    return (binomial(n - 1, k - 1, p) + binomial(n - 1, k, p)) % p;
}

#endif

#ifdef solution_PascalsTriangleDP

// nCk mod p using dynamic programming
int binomial(int n, int k, int p)
{
    // dp[i][j] stores iCj
    vector<int> dp((n + 1) * (k + 1));
    auto id = [&dp, &k](int x, int y) -> int
    { return x * (k + 1) + y; };

    // base cases described above
    for (int i = 0; i <= n; i++)
    {
        /*
         * i choose 0 is always 1 since there is exactly one way
         * to choose 0 elements from a set of i elements
         * (don't choose anything)
         */
        dp[id(i, 0)] = 1;
        /*
         * i choose i is always 1 since there is exactly one way
         * to choose i elements from a set of i elements
         * (choose every element in the set)
         */
        if (i <= k)
            dp[id(i, i)] = 1;
    }

    for (int i = 0; i <= n; i++)
        for (int j = 1; j <= min(i, k); j++)
            if (i != j) // skips over the base cases
                // uses the recurrence relation above
                dp[id(i, j)] = (dp[id(i - 1, j - 1)] + dp[id(i - 1, j)]) % p;

    return dp[id(n, k)]; // returns nCk modulo p
}

#endif

#ifdef solution_factorial

constexpr int MAXN((int)1e6);
constexpr int MOD((int)1e9 + 7);

long long fac[MAXN + 1];
long long inv[MAXN + 1];

long long exp(long long x, long long n, long long m)
{
    x %= m;
    long long res = 1;
    while (n > 0)
    {
        if (n & 1)
            res = res * x % m;
        x = x * x % m;
        n >>= 1;
    }
    return res;
}

void factorial()
{
    fac[0] = 1;
    for (int i = 1; i <= MAXN; i++)
        fac[i] = fac[i - 1] * i % MOD;
}

void inverses()
{
    inv[MAXN] = exp(fac[MAXN], MOD - 2, MOD);
    for (int i = MAXN; i >= 1; i--)
        inv[i - 1] = inv[i] * i % MOD;
}

long long choose(int n, int r) { return fac[n] * inv[r] % MOD * inv[n - r] % MOD; }

int main()
{
    factorial();
    inverses();
    int n;
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        int a, b;
        cin >> a >> b;
        cout << choose(a, b) << '\n';
    }
}

#endif
