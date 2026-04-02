// Problem Link: https://atcoder.jp/contests/dp/tasks/dp_e

#include <bits/stdc++.h>
using namespace std;

constexpr int N_MAX((int)1e2);
constexpr int totalV_MAX((int)1e5);
pair<int, int> items[N_MAX + 1]; // weight, value
long long dp[totalV_MAX + 1];    // dp[i] is equal to min. weight required to achieve the value

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int V = 0;
    int N, W; // no. of items and knapsack capacity
    cin >> N >> W;
    for (int i = 1; i <= N; i++)
    {
        cin >> items[i].first >> items[i].second;
        V += items[i].second;
    }

    fill_n(dp, totalV_MAX + 1, LLONG_MAX);
    dp[0] = 0;

    /*
    IMP: WE NEED TO ITERATE OVER THE ITEMS INSIDE WHICH WE ITERATE OVER VALUES AS OTHERWISE SAME ITEM MAY BE COUNTED TWICE
    IN INNER LOOP OF ITERATING THROUGH VALUES, WE NEED TO ITERATE FROM MAX VALUE TO ITEM'S VALUE I.E. BACKWARD NOT FORWARD AS INSIDE THE INNER LOOP WE USE THE LOGIC OF UPDATING DP ARRAY AT ITEM'S INDEX BY INDEX - VALUE OF ITEM SO IF WE GO FORWARD THE INDEX - VALUE MAY HAVE THE ITEM AND SO CAN THE IDNEX SO IT IS NOT CORRECT
    */
    for (int i = 1; i <= N; i++)
    {
        int w = items[i].first;
        int v = items[i].second;
        for (int j = V; j >= v; j--)
            dp[j] = dp[j - v] != LLONG_MAX ? min(dp[j], dp[j - v] + w) : dp[j];
    }

    // NOTE: Instead of updating ans with every change in dp, atlast updating ans iterating through whole dp is cleaner and standard
    int ans = 0;
    for (int j = 0; j <= V; j++)
        if (dp[j] <= W)
            ans = j;

    cout << ans << '\n';
    return 0;
}
