// Problem Link: https://www.codechef.com/practice/course/zco-inoi-problems/INOIPRAC/problems/INOI1602

#include <bits/stdc++.h>
using namespace std;

#define DP_POLY

#ifdef BRUTE_FORCE_EXP

int recurse(const vector<int> &B, const vector<int> &V, vector<bool> used, int ind, const int &K)
{
    if (ind == used.size())
    {
        int res = 0;

        stack<int> st;
        for (int i = 1, sz = used.size(); i < sz; i++)
            if (used[i])
            {
                res += V[i];

                int b = B[i];
                if (!st.empty())
                {
                    int open_b = st.top();

                    if (b == open_b + K)
                        st.pop();
                    else if (b <= K)
                        st.emplace(b);
                    else
                        return 0;
                }
                else if (b > K)
                    return 0;
                else
                    st.emplace(b);
            }

        if (st.empty())
            return res;
        else
            return 0;
    }

    int f = recurse(B, V, used, ind + 1, K);

    used[ind] = true;
    int t = recurse(B, V, used, ind + 1, K);

    return max(t, f);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;

    vector<int> V(N + 1);
    for (int i = 1; i <= N; i++)
        cin >> V[i];

    vector<int> B(N + 1);
    for (int i = 1; i <= N; i++)
        cin >> B[i];

    vector<bool> used(N + 1, false);
    cout << recurse(B, V, used, 1, K) << '\n';

    return 0;
}

#endif

#ifdef DP_POLY

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;

    vector<int> V(N + 1), B(N + 1);
    for (int i = 1; i <= N; i++)
        cin >> V[i];
    for (int i = 1; i <= N; i++)
        cin >> B[i];

    /*
    RANGE DP

    dp[l][r] is the max subsequence value for [l, r]

    CASE - 1: Select l
    then find m such that B[m] = B[l] + K
    so we need max (V[l] + V[m] + dp[l+1][m-1] + dp[m+1][r]) for all l < m <= r

    CASE - 2: Don't select r
    then we need dp[l-1][r]

    We take max of case 1 and 2

    BASE CASE: dp[i][i] = 0
    */

    vector<vector<int>> dp(N + 1, vector<int>(N + 1));

    for (int sz = 2; sz <= N; sz++)
        for (int l = 1, end = N - sz + 1; l <= end; l++)
        {
            int r = l + sz - 1;

            int case2 = 0;
            for (int m = l + 1; m <= r; m++)
                if (B[m] == B[l] + K)
                    if (m < r)
                        case2 = max(case2, V[m] + V[l] + dp[l + 1][m - 1] + dp[m + 1][r]);
                    else
                        case2 = max(case2, V[m] + V[l] + dp[l + 1][m - 1]);

            dp[l][r] = max({dp[l][r], dp[l + 1][r], case2});
        }

    cout << dp[1][N] << '\n';
    return 0;
}

#endif
