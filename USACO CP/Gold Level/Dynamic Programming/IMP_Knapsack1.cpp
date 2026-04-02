// Problem Link: https://atcoder.jp/contests/dp/tasks/dp_d

#include <bits/stdc++.h>
using namespace std;

#define solution_iterative1D

constexpr int N_MAX((int)1e2);
constexpr int W_MAX((int)1e5);
pair<int, int> items[N_MAX + 1]; // weight, value

#ifdef solution_recursive

long long dp[N_MAX + 1][W_MAX + 1]; // max value if included and if not included

long long func(int index, int wt)
{
    if (index)
    {
        if (dp[index][wt] == -1)
            return dp[index][wt] = wt >= items[index].first ? max(func(index - 1, wt - items[index].first) + items[index].second, func(index - 1, wt)) : func(index - 1, wt);
        else
            return dp[index][wt];
    }
    else
        return dp[index][wt] = 0;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, W; // no. of items and knapsack capacity
    cin >> N >> W;
    for (int i = 1; i <= N; i++)
        cin >> items[i].first >> items[i].second;

    memset(dp, -1, sizeof(dp));
    cout << func(N, W) << '\n';
    return 0;
}

#endif

#ifdef solution_iterative1D

long long dp[W_MAX + 1]; // dp[w] = maximum value achievable using items[0 ..i - 1] with total weight ≤ w

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, W;
    cin >> N >> W;
    for (int i = 0; i < N; i++)
        cin >> items[i].first >> items[i].second;

    for (int i = 0; i < N; i++)
        for (int w = W; w >= items[i].first; w--) // For all possible weights which ofc is greater than or equal to item's weight and till given knapsack capcacity we need to check if its worth to fill the item in
            dp[w] = max(dp[w], dp[w - items[i].first] + items[i].second);

    cout << dp[W] << '\n';
    return 0;
}

#endif

#ifdef solution_iterative2D

long long dp[N_MAX + 1][W_MAX + 1];
// dp[i][w] = maximum value using first i items with capacity w

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, W;
    cin >> N >> W;
    for (int i = 1; i <= N; i++)
        cin >> items[i].first >> items[i].second;

    // base case: dp[0][w] = 0 (no items → no value)
    memset(dp, 0, sizeof(dp));

    // ONLY the loop area changes here
    for (int i = 1; i <= N; i++)
    {
        for (int w = 0; w <= W; w++)
        {
            // not take item i
            dp[i][w] = dp[i - 1][w];

            // take item i (if it fits)
            if (w >= items[i].first)
            {
                dp[i][w] = max(dp[i][w],
                               dp[i - 1][w - items[i].first] + items[i].second);
            }
        }
    }

    cout << dp[N][W] << '\n';
    return 0;
}

#endif

/*
1. Memset works fine for 0 and -1 filling in 2D arrays too
*/
