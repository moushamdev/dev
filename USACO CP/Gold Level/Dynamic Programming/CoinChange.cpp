// Problem Link: https://leetcode.com/problems/coin-change/description/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        vector<long long> dp(amount + 1, -1);
        dp[0] = 0;
        for (int i = 0; i <= amount; i++) {
            if (dp[i] == -1)
                continue;
            for (int& coin : coins)
                if (1LL * i + coin <= amount)
                    dp[i + coin] = dp[i+coin] == -1 ? dp[i] + 1 : min(dp[i+coin], dp[i] + 1);
        }
        return dp[amount];
    }
};
