// Problem Link: https://leetcode.com/problems/longest-increasing-subsequence/description/

#include <bits/stdc++.h>
using namespace std;

#define solution_greedyDP

#ifdef solution_tabulationDP

class Solution
{
public:
    int lengthOfLIS(vector<int> &nums)
    {
        int len = nums.size();
        vector<int> dp(len, 1);

        // IMP: dp AND ans SHOULD BE SET TO 1 NOT 0

        int ans = 1;
        for (int i = 1; i < len; i++)
        {
            for (int j = i - 1; j >= 0; j--) // NOTE: Both forward and backward iteration are fine
                if (nums[i] > nums[j])
                    dp[i] = max(dp[i], dp[j] + 1);
            ans = max(ans, dp[i]); // We can either update every time like this or at the end use std::max_element
        }

        return ans;
    }
};

#endif

#ifdef solution_greedyDP

class Solution
{
public:
    int lengthOfLIS(vector<int> &nums)
    {
        vector<int> tails;

        /*
        IDEA ():
            1. tails[k] = the smallest possible ending value of an increasing subsequence of length k+1 seen so far.
            2. For each element x in nums:
               - Find the first index pos such that tails[pos] >= x.
               - If such pos exists, replace tails[pos] = x (x gives a better ending for a subsequence of the same length).
               - Otherwise, append x (we found a longer increasing subsequence).
            3. Only one position is ever updated because a single element can only end one specific subsequence length.
            4. tails.size() equals the length of the LIS.
            5. NOTE: tails does not represent the actual LIS; it only encodes optimal ending values for each length.
        */

        for (int &elt : nums)
        {
            auto it = lower_bound(tails.begin(), tails.end(), elt);

            if (it == tails.end())
                tails.push_back(elt);
            else
                *it = elt;
        }

        return tails.size();
    }
}

#endif
