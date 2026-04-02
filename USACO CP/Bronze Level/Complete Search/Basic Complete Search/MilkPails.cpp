// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=615

#include <bits/stdc++.h>
using namespace std;

#define solution_NumberTheory

#ifdef solution_BruteForce
// O(min(X, Y)) -> Better when M is large whereas X, Y are relatively small so min(X, Y) << M/g

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("pails.in", "r", stdin);
    freopen("pails.out", "w", stdout);

    int X, Y, M;
    cin >> X >> Y >> M;

    if (X > Y)
        swap(X, Y);

    int res = 0;
    int i = 0;
    while (true)
    {
        int m = M - X * i;
        i++;
        if (m < 0)
            break;

        m %= Y;
        res = max(res, M - m);
    }

    cout << res << '\n';
    return 0;
}

#endif

#ifdef solution_NumberTheory
// O(log n + M/g) -> Better when X, Y are large i.e. g is large so M/g becomes small

/*
THEORY:

We want to maximize:
    Xx + Yy <= M where x, y >= 0 integers

Let g = gcd(X, Y)

Key Procedure:
    1. Any value of form Xy + Yy must be multiple of g
    2. So best possible ans is k = floor(M/g) * g
    3. Now we need to check if this k can be written as: Xx + Yy = k with x, y >= 0
    4. Reduce eqn by g: X'x + Y'y = k' where X' = X/g, Y' = Y/g, k' = k/g
    5. Solve modular eqn: Y'y = k' (mod X') gives a vlid residue class for y
    6. General solution: y = y0 + tX'
    7. We need: y0 >= 0 and x >= 0 i.e. y0 <= k/Y -> If we succesfully get then return k
    8. If not valid, decrease k by g and repeat (only multiples of k are achievable so we do k then we do k-g and so on)
*/

// extgcd(a, b, x, y) finds x, y such that ax + by = gcd(a, b) and returns gcd(a, b)
long long extgcd(long long a, long long b, long long &x, long long &y)
{
    if (b == 0)
    {
        x = 1;
        y = 0;
        return a;
    }

    long long x1, y1;
    long long g = extgcd(b, a % b, x1, y1); // b(x1) + (a % b)(y1) = g => ay1 + b(x1 - floor(a / b) * y1) = g

    x = y1;
    y = x1 - (a / b) * y1;

    return g;
}

// solve(X, Y, M) returns maximum value of Xx + Yy <= M
long long solve(long long X, long long Y, long long M)
{
    long long x, y;
    long long g = extgcd(X, Y, x, y);

    long long Xg = X / g;
    long long Yg = Y / g;

    for (long long k = M / g * g; k >= 0; k -= g)
    {
        // RHS of Y'y = k' mod X'
        long long rhs = k / g % Xg; // k' is k / g

        // We need y such that Y'y congruent to rhs but to transfer Y' to right hand side to get left hand side solely as y we need to gte modular inverse as mod doesn't allow division
        long long invY, temp;
        extgcd(Yg, Xg, invY, temp);
        /*
        Now (Yg) * invY + (Xg) * temp = 1 as gcd(Xg, Yg) = 1
        So (Yg) * invY = 1 mod Xg
        */
        // NORMALIZE inverse into [0, Xg)
        invY = (invY % Xg + Xg) % Xg;

        // Solve for y0
        long long y0 = (rhs * invY) % Xg;

        // Check if the solution is stable
        if (y0 * Y <= k)
            return k;
    }

    return 0; // If no solution found, only possibility is x = 0, y = 0 => Xx + Yy = 0
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("pails.in", "r", stdin);
    freopen("pails.out", "w", stdout);

    long long X, Y, M;
    cin >> X >> Y >> M;

    cout << solve(X, Y, M) << '\n';
    return 0;
}

#endif
