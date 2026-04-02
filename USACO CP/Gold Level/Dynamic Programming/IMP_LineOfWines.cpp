// Problem Link: https://www.geeksforgeeks.org/dsa/maximum-profit-sale-wines/

#include <bits/stdc++.h>
using namespace std;

#define solution3_BottomUp

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> price;
    price.reserve(N);
    for (int i = 0; i < N; i++)
    {
        int elt;
        cin >> elt;
        price.emplace_back(elt);
    }

#ifdef solution1_BottomUp

    vector<long long> dp((N + 1) * N); // dp[id(L, R)] = max price we can get from interval [L, R] and we don't need year as a state as we can derive it from L and R as year = N - R + L
    auto id = [&](int L, int R) -> int
    { return L * N + R; };

    for (int l = N - 1; l >= 0; l--)
    {
        for (int r = l; r < N; r++)
        {
            int year = N - r + l;
            if (l == r)
                dp[id(l, r)] = 1LL * price[l] * year;
            else
                dp[id(l, r)] = max(
                    dp[id(l + 1, r)] + 1LL * price[l] * year,
                    dp[id(l, r - 1)] + 1LL * price[r] * year);
        }
    }

    cout << dp[id(0, N - 1)];

#endif

#ifdef solution2_TopDown

    vector<long long> dp(N * N); // dp[l][r] is max profit obtainable so far assuming wines l ... r are not sold yet, i.e. wines outside [l, r] are already sold and wines inside [l, r] are remaining
    // This way of dp we don't need stack anymore as dp[l][r] is not max profit in [l, r] so we don't need dp[0, N-1] but max(dp[i][i] + price[i] * year_end) for all i in 0 ... n-1
    auto id = [&](int x, int y) -> int
    { return x * N + y; };

    for (int len = N; len >= 1; len--) // top-down: we start from len = N
    {
        for (int l = 0; l + len - 1 < N; l++)
        {
            int r = l + len - 1;
            int sold = l + (N - 1 - r); // compute no. of wines sold
            int year = sold + 1;        // current year

            if (l + 1 <= r)
                dp[id(l + 1, r)] = max(dp[id(l + 1, r)], dp[id(l, r)] + 1LL * price[l] * year);
            if (l <= r - 1)
                dp[id(l, r - 1)] = max(dp[id(l, r - 1)], dp[id(l, r)] + 1LL * price[r] * year);
        }
    }

    long long ans = 0;
    for (int i = 0; i < N; i++)
        ans = max(ans, dp[id(i, i)] + 1LL * price[i] * N);

#endif

#ifdef solution3_BottomUp

    /*

    dp[l][r] is defined as,
    best score if we only have wines [l, r] and we start selling them from YEAR 1

    Concept:
       - Suppose we have wines with prices a, b, c
       - We sell them starting at year 1 => multipliers 1, 2, 3 and at year 2 => multipliers 2, 3, 4
       - Comparing the total scores (2a + 3b + 4c) - (1a + 2b + 3c) = a + b + c
       - If we increase every multiplier by 1 then no matter the order the total score increases by sum of all values
       - If [L, R] actually starts at year k instead of 1 then real profit(L, R) = dp[L][R]  + (k-1) * sum(L ... R)

    Base Case thus becomes,
    if L == R then dp[L][L] = price[L] * 1

    Transition:
        - If we sell L first then gain: price[L] * 1 and remaining [L+1, R] starts at year 2 equivalent to dp[L+1][R] + sum(L+1 ... R)
        - If we sell R first then gain: price[R] * 1 and remaining [L, R-1] starts at year 2 equivalent to dp[L][R-1] + sum(L ... R-1)
        - Thus we take the max of them

    */
    vector<long long> pref(N + 1); // To get sum(L ... R) in O(1) time
    for (int i = 0; i < N; i++)
        pref[i + 1] = pref[i] + price[i];

    vector<long long> dp(N * N);
    auto id = [&](int x, int y) -> int
    { return x * N + y; };

    for (int i = 0; i < N; i++)
        dp[id(i, i)] = price[i]; // Setup base cases

    for (int len = 2; len <= N; len++) // from intervals of size >= 2
    {
        for (int l = 0; l + len - 1 < N; l++)
        {
            int r = l + len - 1;
            dp[id(l, r)] = max(price[l] + dp[id(l + 1, r)] + (pref[r + 1] - pref[l + 1]), price[r] + dp[id(l, r - 1)] + (pref[r] - pref[l]));
        }
    }

    cout << dp[id(0, N-1)];

#endif

    return 0;
}
