// Problem link: https://usaco.org/index.php?page=viewproblem2&cpid=1493

#include <bits/stdc++.h>
using namespace std;

#define MAX_LIM 100

vector<vector<int>> divisors(MAX_LIM + 1); // divisors[i] stores vector of all divisors of i

void divisor_sieve()
{
    int lim = MAX_LIM >> 1;
    for (int i = 1; i <= lim; i++)
        for (int j = i << 1; j <= MAX_LIM; j += i)
            divisors[j].emplace_back(i);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    divisor_sieve();

    int T;
    cin >> T;

    while (T--)
    {
        int N, K;
        cin >> N >> K;

        vector<int> pos_int(N);
        for (auto &pos : pos_int)
            cin >> pos;

        vector<int> dp(N * N);
        auto id = [&N](int a, int b)
        { return a * N + b; };

        // Base Case
        for (int i = 0; i < N; i++)
            dp[id(i, i)] = 1;

        // Memoization
        for (int sz = 2; sz <= N; sz++)
            for (int l = 0; l <= N - sz; l++)
            {
                int r = l + sz - 1; // [l, r]
                int min_dp = MAX_LIM;

                // divisor case
                for (const int &divisor : divisors[sz])
                {
                    /*
                    if (divisor == sz) // VERY VERY IMP EDGE CASE -> FOR DIVISOR CONTAINS each number as its divisor too
                        continue;      // If divisor == sz then end = sz/divisor - 1 = 0 and start < end never so loop never runs so working stays falls but it won't work
                    */

                    bool working = true;

                    for (int start = 0, end = (sz / divisor) - 1; start < end; start++)
                        if (!equal(pos_int.begin() + l + (divisor * start), pos_int.begin() + l + (divisor * (start + 1)), pos_int.begin() + l + (divisor * (start + 1)), pos_int.begin() + l + (divisor * (start + 2))))
                        {
                            working = false;
                            break;
                        }

                    if (working)
                        min_dp = min(min_dp, dp[id(l, l + divisor - 1)]);
                }

                // other case
                for (int i = l; i < r; i++)
                    min_dp = min(min_dp, dp[id(l, i)] + dp[id(i + 1, r)]);

                dp[id(l, r)] = min_dp;
            }

        if (dp[id(0, N - 1)] > K)
            cout << "NO\n";
        else
            cout << "YES\n";
    }

    return 0;
}
