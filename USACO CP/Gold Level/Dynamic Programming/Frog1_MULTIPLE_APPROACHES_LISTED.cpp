// Problem Link: https://atcoder.jp/contests/dp/tasks/dp_a

#include <bits/stdc++.h>
using namespace std;

/*
IMP: GREEDY FAILS
Like, say for h = [0, 8, 7, 6, 20, 100, 0]
greedy says 0 -> 7 -> 6 -> 20 -> 0
but optimal 0 -> 7 -> 20 -> 0
*/

constexpr int DEFENSIVE_CONST(5);
constexpr int N_MAX(1e5);
int heights[N_MAX + DEFENSIVE_CONST];
long long dp[N_MAX + DEFENSIVE_CONST];

#define solution_genericPull

#ifdef solution_recursive

long long calc_topDown(int t_index)
{
    if (dp[t_index] != -1)
        return dp[t_index];
    else
        return dp[t_index] = min(calc_topDown(t_index - 1) + abs(heights[t_index - 1] - heights[t_index]), calc_topDown(t_index - 2) + abs(heights[t_index - 2] - heights[t_index]));
}

long long calc_bottomUp(int t_index, int curr)
{
    // We could also use == or >= but > just for the sake of defensive programming
    if (curr > t_index)
        return dp[t_index];
    dp[curr] = min(dp[curr - 1] + abs(heights[curr - 1] - heights[curr]), dp[curr - 2] + abs(heights[curr - 2] - heights[curr]));
    return calc_bottomUp(t_index, curr + 1);
}

int main()
{
    memset(dp, -1, sizeof(dp));
    int N;
    cin >> N;
    for (int i = 0; i < N; i++)
        cin >> heights[i];
    dp[0] = 0;
    dp[1] = abs(heights[0] - heights[1]);

    cout << calc_bottomUp(N - 1, 2) << '\n';
    return 0;
}

#endif

#ifdef solution_iterative

int main()
{
    memset(dp, -1, sizeof(dp));
    int N;
    cin >> N;
    for (int i = 0; i < N; i++)
        cin >> heights[i];

    dp[0] = 0;
    dp[1] = abs(heights[0] - heights[1]);

#ifdef top_down

    // Start from the target state n, delay computing a state until all its dependencies are computed, and use a stack to remember “what to come back to”.
    stack<int> st;
    st.push(N - 1);
    while (!st.empty())
    {
        int x = st.top();
        st.pop();        // Pop a state to process -> this is the current recursive frame
        if (dp[x] != -1) // Skip already computed states
            continue;
        // Push dependencies and then what we are computing
        if (dp[x - 1] == -1 || dp[x - 2] == -1)
        {
            if (dp[x - 1] == -1)
                st.push(x - 1);
            if (dp[x - 2] == -1)
                st.push(x - 2);
            st.push(x); // come back later
        }
        else
            // Main DP computation logic
            dp[x] = min(dp[x - 1] + abs(heights[x] - heights[x - 1]), dp[x - 2] + abs(heights[x] - heights[x - 2]));
    }

#endif

#ifdef bottom_up // CONSIDERED TO BE OVERALL BEST

    for (int i = 2; i < N; i++)
        dp[i] = min(dp[i - 1] + abs(heights[i - 1] - heights[i]), dp[i - 2] + abs(heights[i - 2] - heights[i]));

#endif

    cout << dp[N - 1] << '\n';
    return 0;
}

#endif

#ifdef solution_genericPush

int main()
{
    int N;
    cin >> N;
    for (int i = 0; i < N; i++)
    {
        cin >> heights[i];
    }
    fill(dp, dp + N, INT_MAX);

    // dp[N] is the minimum cost to get to the Nth stone
    // dp[0] = 0 is our base case since we're already at the first stone
    dp[0] = 0;

    // for each state, calculate the states it leads to
    for (int i = 0; i < N - 1; i++)
    {
        // jump one stone
        dp[i + 1] = min(dp[i + 1], dp[i] + abs(heights[i] - heights[i + 1]));
        // jump two stones
        if (i + 2 < N)
            dp[i + 2] = min(dp[i + 2], dp[i] + abs(heights[i] - heights[i + 2]));
    }

    cout << dp[N - 1] << endl;
    return 0;
}

#endif

#ifdef solution_genericPull

int main()
{
    int N;
    cin >> N;
    for (int i = 0; i < N; i++)
    {
        cin >> heights[i];
    }
    fill(dp, dp + N, INT_MAX);
    // dp[0] = 0 is our base case since we're already at the first stone
    dp[0] = 0;

    // for each state, process the states that lead to it
    for (int i = 1; i < N; i++)
    {
        // jump one stone
        if (i - 1 >= 0)
            dp[i] = min(dp[i], dp[i - 1] + abs(heights[i] - heights[i - 1]));
        // jump one stone
        if (i - 2 >= 0)
            dp[i] = min(dp[i], dp[i - 2] + abs(heights[i] - heights[i - 2]));
    }

    cout << dp[N - 1] << endl;
    return 0;
}

#endif
