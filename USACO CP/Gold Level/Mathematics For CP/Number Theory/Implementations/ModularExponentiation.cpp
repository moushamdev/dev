#include <bits/stdc++.h>
using namespace std;

constexpr int m((int)1e9 + 7);

/*
ASSUMPTIONS FOR BINARY EXPONENTIATION
   -> a, b < 1e9
   -> m ~ 1e9
*/

int binaryExp_recur(int a, int b)
{
    if (b == 0)
        return 1;
    int res = binaryExp_recur(a, b / 2);
    if (b & 1)
        return (a * ((res * 1LL * res) % m)) % m;
    else
        return (res * 1LL * res) % m;
}

int binaryExp_iter(int a, int b)
{
    int ans = 1;
    // Loop invariant is ans * (a ^ b) congruent to (original_a) ^ (original_b) modulo m
    while (b)
    {
        if (b & 1)
            ans = (ans * 1LL * a) % m;
        a = (a * 1LL * a) % m;
        b >>= 1;
    }
    return ans;
}

// LARGE EXPONENTIATION (For constraints not necessarily in the ranges of binary exponentiation -> a, b, m ~ 1e18 solved in cases of each of them being large as follows in the next functions)

constexpr long long M((long long)1e18);

// Case-I: a <= 1e18; b, m <= 1e9
// Just take a % m in the beginning and use normal binary exponentiation

// Case-II: a, m <= 1e18; b <= 1e9
long long binaryMultiply(long long a, long long b)
{
    long long ans = 0;
    while (b > 0)
    {
        if (b & 1)
            ans = (ans + a) % M;
        a = (a << 1) % M;
        b >>= 1;
    }
    return ans;
}
long long largeExp(long long a, int b)
{
    long long ans = 1;
    while (b)
    {
        if (b & 1)
            ans = binaryMultiply(ans, a) % M;
        a = binaryMultiply(a, a) % M;
        b >>= 1;
    }
    return ans;
}

// Case-III: b <= 1e18, still according to other constraints we can use the same code (either binary or large exponentiation) as anyways the while loop runs log b times which is gonna be small

// Case-IV: b > 1e18 too, like for computing forms liek x ^ (y ^ z) where b = (y ^ z) can exceed long long data type even (basically can be > 1e18 too), and we can't take mod M in power (mathematically inconsistent) so we use Euler's theorem
int modularExponentiation(int a, long long b, int m)
{
    int ans = 1;
    while ( b > 0)
    {
        if (b & 1)
            ans = (ans * 1LL * a) % m;
        a = (a * 1LL * a) % m;
        b >>= 1;
    }
    return ans;
}
// Say question is x ^ (y ^ z)
// Call like: modularExponentiation(x, modularExponentiation(y, z, M-1), M)
