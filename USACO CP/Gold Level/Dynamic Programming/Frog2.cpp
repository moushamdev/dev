// Problem Link: https://atcoder.jp/contests/dp/tasks/dp_b

#include <bits/stdc++.h>
using namespace std;

constexpr int N_MAX(1e5);
int heights[N_MAX];
int dp[N_MAX];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;
    for (int i = 0; i < N; i++)
        cin >> heights[i];

    dp[0] = 0;
    fill(dp + 1, dp + N, INT_MAX);

    for (int i = 1; i < N; i++)
    {
        for (int j = 1; j <= K; j++)
        {
            if (i - j >= 0)
                dp[i] = min(dp[i], dp[i - j] + abs(heights[i - j] - heights[i]));
            else
                break;
        }
    }

    cout << dp[N - 1] << '\n';
    return 0;
}
