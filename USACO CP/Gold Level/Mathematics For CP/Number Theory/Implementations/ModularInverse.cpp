#include <bits/stdc++.h>
using namespace std;

#define solution_euclidDivision

#ifdef solution_fermat // Only if modulo is to be taken with a prime

constexpr int M((int)1e9 + 7);

long long inverse(long long n, long long mod = M)
{
    return [](long long base, long long exp) -> long long
    {
        base %= mod;
        long long res = 1;
        while (exp > 0)
        {
            if (exp & 1)
                res = res * base % mod;
            base = base * base % mod;
            exp >>= 1;
        }
        return res;
    }(n, mod - 2);
}

#endif

#ifdef solution_euclidDivision // Still modulo taken with a prime

constexpr int MOD(1000003);

int modular_inv(int x)
{
    return x <= 1 ? x : MOD - (MOD / x) * modular_inv(MOD % x) % MOD;
}

int inv[MOD];

void precompute()
{
    inv[1] = 1;
    for (int i = 2; i < MOD; i++)
        inv[i] = MOD - MOD / i * inv[MOD % i] % MOD;
}

#endif
