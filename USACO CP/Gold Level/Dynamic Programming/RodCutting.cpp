// Problem Link: https://www.geeksforgeeks.org/dsa/cutting-a-rod-dp-13/

#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    int cutRod(vector<int> &price)
    {
        int n = price.size();
        vector<unsigned> dp(n + 1, 0);

        for (int i = 1; i <= n; i++)
            for (int cut = 1; cut <= i; cut++)
                dp[i] = max(dp[i], price[cut - 1] + dp[i - cut]);
        return dp[n];
    }
};

/*
1. Inside class we can't use () to initialize we either need {} or =
2. For large arrays use static keyword inside class for sure or else use heap allocated vector
3. Inside class, static says it exists doesn't allocate memory, so outside class we need typename className::var_nam if the variable is ODR (One Definition Rule) -used (be it inside class or outside) like used as pointer or reference, or if array used to get to some element of the array, etc. For compile time constants, using like int A = N where N is a compile time static constexpr doesn't require extra definition as it is substituted by compiler but for non compile time const, we require definition as even this is ODR-use
4. Use static variables as className::var_name = ....;
5. In gfg, leetcode, etc using static is not good practice as multiple test cases may be ran in one run unlike olympiads
6. GFG Inconsistency: even if said 1-indexed try 0 indexed
*/
