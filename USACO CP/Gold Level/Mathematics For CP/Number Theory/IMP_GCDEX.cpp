// Problem Link: https://www.spoj.com/problems/GCDEX/

#include <bits/stdc++.h>
using namespace std;

#define solution_DivisorSieve_DirichletConvolution

#ifdef solution_DivisorSieve_DirichletConvolution // Convolution: Combine two arithmetic rules by summing over divisors

// maximum n is ≤ 10⁶ – 10⁷, there are many queries, precomputation possible

/*
IDEA CONCEPT:
   - Queries ask us for sum of gcd between all the numbers smaller than n
   - We define f(n, d) as how many numbers less or equal than n have the gcd equal to d
   - f(n, d) = f(n/d, 1) as by choosing 2 coprime numbers a and b such a, b <= n/d we can make sure a*d, b*d <= n and gcd(a*d, b*d) = d thus contributing to the global ans
   - f(n/d, 1) are basically pairs of all coprime number s <= n/d
   - So we precompute phi array where phi[n] = ETF value of n.
   - Now we build array G, where firstly we iterate from d = 1 to MAXN, inside which we iterate over n = 2d, 3d and so on till <= MAXN and add to G[n] the expression d * phi[n/d] but this gives summation of (d * f(n/d, 1)) but only over all d | n => Now, f(n/d, 1) gives values of a < n such that gcd(a, n) = d so summation of d * f(n/d, 1) is summation of gcd(a, n) over all a < n
   - So we built prefix sum of G array to have sum of gcd of all a, b under n not necessarily just a, n
*/

constexpr int MAXN((int)1e6);
int phi[MAXN + 1];
long long G[MAXN + 1]; // Actual ans: G[n] = summation doe all d|n and d < n of (d . f(n/d, 1))

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // ETF Precomputation
    for (int i = 1; i <= MAXN; i++)
        phi[i] = i;
    for (int i = 2; i <= MAXN; i++)
        if (phi[i] == i)
            for (int j = i; j <= MAXN; j += i)
                phi[j] -= phi[j] / i;

    // Build G array (ans)
    for (int d = 1; d <= MAXN; d++)
        for (int n = d * 2; n <= MAXN; n += d) // IMP: START FROM d * 2 AND NOT d AS THE QUESTION SAYS i, j WHERE j STARTS FROM i + 1 I.E. NO PAIR a, a
            G[n] += 1LL * d * phi[n / d];      // Now G[n] = summation a = 1 to n-1 of gcd(a, n) but we need all pairs not just a, n but all pairs a, b so now we do prefix sum
    for (int i = 2; i <= MAXN; i++)
        G[i] += G[i - 1];

    /*
    bool rem = true;
    do
    {
        int N;
        cin >> N;
        if (N == 0)
            rem = false;
        else
            cout << G[N] << '\n';
    } while (rem);
    */

    // Instead we can simply do
    int N;
    while (cin >> N && N != 0)
        cout << G[N] << '\n';

    return 0;
}

#endif

#ifdef solution_DirichletHyperbola // Dirichlet Hyperbola Method used when evaluating sums of the form: sum_{d=1..n} d * f(floor(n/d)) where floor(n/d) takes only O(2*sqrt(n)) distinct values.

// n can be very large (1e10 – 1e12), number of queries is small,
// so we cannot precompute everything up to n.

/*
MATHEMATICAL IDEA (GLOBAL):

We want:
    sum_{1 <= a < b <= n} gcd(a, b)

Rewrite by fixing b:
    = sum_{b=2..n} sum_{a=1..b-1} gcd(a, b)

For fixed b:
    sum_{a=1..b} gcd(a, b) = sum_{d|b} d * phi(b/d)
(the numbers with gcd = d correspond to phi(b/d))

So:
    sum_{a=1..b-1} gcd(a, b)
    = sum_{d|b} d * phi(b/d) - b

Summing over b and rearranging gives:
    G(n) = sum_{d=1..n} d * ( S(floor(n/d)) - 1 )

where:
    S(x) = sum_{k=1..x} phi(k)
*/

constexpr int MAX_N((int)1e6);

long long phi[MAX_N + 1];                 // prefix sum of phi
unordered_map<long long, long long> memo; // memoization for S(x)

// Returns S(x) = sum_{k=1..x} phi(k)
inline long long solve(long long x)
{
    if (x <= MAX_N)
        return phi[x];
    if (memo.count(x))
        return memo[x];

    /*
    DERIVATION OF RECURSION FOR S(x):

    Identity:
        sum_{d|n} phi(d) = n

    Sum both sides for n = 1..x:
        sum_{n=1..x} sum_{d|n} phi(d) = x(x+1)/2

    Swap order:
        sum_{d=1..x} phi(d) * floor(x/d) = x(x+1)/2

    Separate d = 1:
        x + sum_{d=2..x} phi(d) * floor(x/d) = x(x+1)/2

    Rewrite:
        phi(d) * floor(x/d)
        = phi(d) + phi(d) * (floor(x/d) - 1)

    So:
        x + (S(x) - 1)
        + sum_{d=2..x} phi(d) * (floor(x/d) - 1)
        = x(x+1)/2

    The last sum counts all pairs (d, i) with d*i <= x and i >= 2,
    which regroup to:
        sum_{i=2..x} S(floor(x/i))

    Final recursion:
        S(x) = x(x+1)/2 - (x - 1) - sum_{i=2..x} S(floor(x/i))
    */

    long long ans = (1LL * x * (x + 1)) >> 1; // x(x+1)/2
    ans -= (x - 1);

    // We compute sum_{i=2..x} S(floor(x/i)) using hyperbola trick

    long long d = sqrtl(x);
    while ((d + 1) * (d + 1) <= x) ++d;
    while (d * d > x) --d;

    // Part 1: distinct large values of floor(x/i)
    for (long long i = 2; x / i > d; i++)
        ans -= solve(x / i);

    // Part 2: grouped small values (counting repetitions)
    for (long long i = d; i > 1; i--)
        ans -= (x / i - x / (i + 1)) * solve(i);

    return memo[x] = ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // floor(n/i) has O(2*sqrt(n)) distinct values
    memo.reserve(1 << 20);
    memo.max_load_factor(0.7);

    // Precompute phi up to MAX_N
    for (int i = 1; i <= MAX_N; i++)
        phi[i] = i;
    for (int i = 2; i <= MAX_N; i++)
        if (phi[i] == i)
            for (int j = i; j <= MAX_N; j += i)
                phi[j] -= phi[j] / i;

    // Make phi prefix sum: phi[i] = S(i)
    for (int i = 2; i <= MAX_N; i++)
        phi[i] += phi[i - 1];

    long long n;
    while (cin >> n && n != 0)
    {
        __int128 ans = 0;

        /*
        We compute:
            sum_{d=1..n} d * (S(floor(n/d)) - 1)

        floor(n/d) stays constant over ranges:
            v = floor(n/l)
            d in ( n/(v+1), n/v ]

        So we sum d in blocks.
        */

        for (long long l = 1; l <= n;)
        {
            long long v = n / l;     // common value of floor(n/d)
            long long r = n / v;     // last d giving this value

            // sum_{d=l..r} d
            __int128 sum_d = (__int128)(l + r) * (r - l + 1) >> 1;

            ans += sum_d * (solve(v) - 1);
            l = r + 1;
        }

        cout << (unsigned long long)ans << '\n';
    }

    return 0;
}

#endif

