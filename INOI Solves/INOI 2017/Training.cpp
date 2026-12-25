// Problem Link: https://www.codechef.com/practice/course/zco-inoi-problems/INOIPRAC/problems/TINOI17B

#include <bits/stdc++.h>
using namespace std;

#define BASE (10LL)

#define DP_S3

#ifdef EXP_S1 // N <= 20

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, S;
    cin >> N >> S;

    if (N > 20)
        return 0;

    vector<int> E(N + 1);
    for (int i = 1; i <= N; i++)
        cin >> E[i];

    long long max_XV = 0;
    for (int mask = 0, end = (1 << N); mask < end; mask++)
    {
        long long XV = 0;
        long long curr_S = S;
        for (int i = 0; i < N; i++)
            if (mask & (1 << i))
                XV += curr_S * E[i + 1];
            else
            {
                long long temp_S = curr_S;
                long long additive = 0;
                while (temp_S)
                {
                    additive += temp_S % BASE;
                    temp_S /= BASE;
                }

                curr_S += additive * additive * additive;
            }

        max_XV = max(max_XV, XV);
    }

    cout << max_XV << '\n';
    return 0;
}

#endif

#ifdef GREEDY_S2 // E[i] = k for all i

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long S;
    cin >> N >> S;

    vector<int> E(N + 1);
    for (int i = 1; i <= N; i++)
    {
        cin >> E[i];

        if ((i > 1) && (E[i] != E[i - 1]))
            return false;
    }
    int k = E[1];

    /*
    T is Train and B is Battle
    any BBTTBTTBTBBTBBBTTTB etc arrangement of B and T

    Now for any BT, we can instead chnag it to TB to make it more valuable since E[i] = k i.e. doesn't change
    so the arrangement is always gonna be TTTTTTTT....TTBBBBB.....BB
    We gotta find the optimal bondary

    Lets say after i cities, Strength is S
    Then at end experience XV is Sk(N-i)

    find max XV across all i
    */

    long long XV = 0;
    for (int i = 0; i <= N; i++)
    {
        XV = max(XV, 1LL * S * k * (N - i));

        long long temp_S = S;
        long long additional = 0;
        while (temp_S)
        {
            additional += temp_S % BASE;
            temp_S /= BASE;
        }

        S += additional * additional * additional;
    }

    cout << XV << '\n';
    return 0;
}

#endif

#ifdef DP_S3

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    long long S;
    cin >> N >> S;

    vector<int> E(N + 1);
    for (int i = 1; i <= N; i++)
        cin >> E[i];

    /*
    any arrangement of BBBTTBTBTBBBTBTBBTBT,
    IMP INVARIANT
    always at some index i, the S depends solely on number of times it is trained not how the trainings are arranged or how many battles

    so, since there can be 0 to N no. of trainings so there can be only N + 1 no. of possible S
    So we make dp[t][i] is the best possible XV with t no. of trainings after processing city i

    dp[i][t] = max(dp[i-1][t-1], dp[i-1][t] + S[t] * E[i])

    DOMINANCE ARGUMENT:
    for same strength S caused by t trainings,
    among all different arrangements of B and T, the best XV is strictly best

    Optimizing memory to O(N) => Since we only need i-1 while calculating i so only prev we can maintain
    */

    vector<long long> strength(N + 1);
    strength[0] = S;
    for (int i = 1; i <= N; i++)
    {
        long long temp_S = strength[i - 1];
        long long additional = 0;
        while (temp_S)
        {
            additional += temp_S % BASE;
            temp_S /= BASE;
        }

        strength[i] += strength[i - 1] + additional * additional * additional;
    }

    vector<long long> prev(N + 1, -1);
    prev[0] = 0;
    vector<long long> curr(N + 1, -1);
    for (int i = 1; i <= N; i++)
    {
        curr[0] = prev[0] + strength[0] * E[i];
        for (int t = 1; t < i; t++)
            curr[t] = max(prev[t - 1], prev[t] + strength[t] * E[i]);
        curr[i] = prev[i - 1];
        prev = curr;
    }

    cout << *max_element(curr.begin(), curr.end());
    return 0;
}

#endif
