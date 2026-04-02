// Problem Link: https://cses.fi/problemset/task/1633

#include <bits/stdc++.h>
using namespace std;

#define solution_slidingWindowDP

constexpr int M((int)1e9 + 7);
constexpr int N_MAX((int)1e6);
long long dp[N_MAX + 1];

int main()
{
    int n;
    cin >> n;

    dp[0] = 1;

#ifdef solution_normalDP

    constexpr int dice_outcomes[]{1, 2, 3, 4, 5, 6};

    for (int i = 0; i < n; i++)
        for (const int &outcome : dice_outcomes)
            dp[i + outcome] += dp[i] % M;

    cout << dp[n] % M << '\n';

#endif

#ifdef solution_slidingWindowDP

    /*
    If you know how to reach sums like i-1, i-2, ..., i-6 (because the dice can show numbers 1 through 6),
    then the number of ways to reach i is simply the sum of all those ways from the last 6 possible sums.
    Instead of recalculating the sum of these last 6 values from scratch each time (which would take time),
    you can keep track of the sum of the last 6 values at all times and update it as you move forward.
    */

    constexpr int STATES(6);

    long long window_sum = dp[0];
    for (int i = 1; i <= n; i++)
    {
        dp[i] += window_sum % M;
        window_sum += i < STATES ? dp[i] : dp[i] - dp[i-STATES];
    }

    cout << dp[n] << '\n';

#endif

    return 0;
}

/*
1. When direct initializing a c-style array we do int arr[] {1, 2, 3}; not int arr{1, 2, 3};
2. To elements of a c style array when we use range based loop use const lvalue reference not mere lvalue reference
*/
