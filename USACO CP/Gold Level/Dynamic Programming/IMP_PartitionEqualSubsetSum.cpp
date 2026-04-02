// Problem Link: https://leetcode.com/problems/partition-equal-subset-sum/

#include <bits/stdc++.h>
using namespace std;

#define solution_bitset

#ifdef solution_vectorChar

class Solution
{
public:
    bool canPartition(vector<int> &nums)
    {
        int sum = accumulate(nums.begin(), nums.end(), 0);
        if (sum & 1)
            return false;
        sum >>= 1;
        int len = nums.size();
        /*
        In general, DP State is the minimum information required to make all future decisions
        Here, we either need to include or exclude an item, if I stop midway what I need to remember is the sum accounted, and ofc there has to be bound to the sum which is the target
        Since at every step of the iteration we decide if we wanna take an element or not, thus ITERATION AXIS is the elements
        dp[x] = true means using some of the elements in the array we can make sum x
        Transition: To make sum x form the value v of the current element we are at in the iteration, we need to have dp[x-v] true
        Transition direction: We iterate sums from high → low so that dp[j - v] always refers to a sum formed using earlier elements only. But if we instead would've used forward iteration then some index of dp marked true using this element could result to marking of that index + current element value also marked true again using same element
        */
        vector<char> dp(sum + 1);
        dp[0] = true;

        for (int i = 0; i < len; i++)
        {
            for (int j = sum; j >= nums[i]; j--)
                dp[j] |= dp[j - nums[i]];
            if (dp[sum])
                return dp[sum];
        }

        return dp[sum];
    }
};

/*
1. For problems where we choose after either taking or not taking it, we firstly do one of them and based on a condition do other and check which one works
2. a >> 1 doesn't divide, we need to just do a >>= 1
3. We can use |= on booleans (Consider bits properly) -> |= keeps true if atleast any one of a and b is true
*/

#endif

#ifdef solution_vectorBool

class Solution
{
public:
    bool canPartition(vector<int> &nums)
    {
        int sum = accumulate(nums.begin(), nums.end(), 0);
        if (sum & 1)
            return false;
        sum >>= 1;

        vector<bool> dp(sum + 1, false);
        dp[0] = true;

        for (int v : nums)
        {
            for (int j = sum; j >= v; j--)
                dp[j] = dp[j] || dp[j - v]; // IMP: ONE ELEMENT OF vector<bool> IS NOT A bool& BUT A std::_Bit_reference, AND WE CAN'T WORK ON SINGLE BIT SO WE CAN'T DO |=, SO = WORKS AS || PRODUCES A REAL BOOL WHOSE ASSIGNMENT TO THE PROXY IS SUPPORTED
            if (dp[sum])
                return true;
        }

        return dp[sum];
    }
};

#endif

#ifdef solution_bitset

class Solution
{
private:
    static constexpr int MAX_SUM{(int)2e4 + 1};

public:
    bool canPartition(vector<int> &nums)
    {
        int total = accumulate(nums.begin(), nums.end(), 0);
        if (total & 1)
            return false;

        int target = total >> 1;

        bitset<MAX_SUM> bs;
        bs[0] = 1;

        // At a certain iteration, bs is representing which sums are achievable, and bs << v thus represents those sums + v and thus taking bitwise or of bs and bs << v we get bs with all possible sums reachable using v of the iteration
        for (int &v : nums)
        {
            bs |= (bs << v);
            if (bs[target]) // IMP: WE CAN USE operator[] WITH BITSET
                return true;
        }

        return bs[target];
    }
};

/*
1. We need static and not just constexpr as static make sures its existence even without instantiation of the class
*/

#endif
