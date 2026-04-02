// Problem Link: https://leetcode.com/problems/coin-change-ii/description/

#include <bits/stdc++.h>
using namespace std;

#define solution_1D

#ifdef solution_2D

class Solution
{
public:
    int change(int amount, vector<int> &coins)
    {
        int A = amount;
        int C = coins.size();

        // dp has (amount + 1) rows and (coins.size() + 1) columns
        vector<unsigned> dp((A + 1) * (C + 1), 0);

        // IMP: THE VECTOR WILL NOT BE LIKE dp((A+1)*(C+1)-1), LIKE SAY A = 5, C = 10, SO WE HAVE 66 SIZE THAT IS 0, 0 AND 0, 1 AND SO ON TILL 5, 10 WHICH IS 66TH ELEMENT, I.E. INDEX = 65

        // manual 2D indexing
        auto id = [&](int i, int j)
        {
            return i * (C + 1) + j;
        };

        for (int j = 1; j <= C; j++)
        {
            for (int i = 0; i <= A; i++)
            {
                if (i == 0)
                    dp[id(i, j)] = 1;
                else
                {
                    dp[id(i, j)] = dp[id(i, j - 1)];
                    if (i >= coins[j - 1])
                        dp[id(i, j)] += dp[id(i - coins[j - 1], j)];
                }
            }
        }

        return dp[id(A, C)];
    }
};

/*
1. In loops don't use i < nums.size(), instead initlialize size_var = nums.size() and do i < size_var
*/

#endif

#ifdef solution_1D

class Solution
{
public:
    int change(int amount, vector<int> &coins)
    {
        vector<unsigned> ways(amount + 1, 0);

        ways[0] = 1; // one way to make 0: take nothing

        for (int coin : coins)
            for (int i = coin; i <= amount; i++)
                ways[i] += ways[i - coin];

        return ways[amount];
    }
};

#endif

/*
1. Use 1LL even inside array indexing like dp[1LL * i + coin]
2. Choose the right base to avoid extra work in DP
3. Use flat vector with manual indexing instead of 2d vector
4. Running for loop should be made properly keeping in mind cache based optimization options -> for a[i][j] run loop for (int i = ....) { for (int j = .....)} and not vice versa
*/
