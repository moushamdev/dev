// Problem Link: https://leetcode.com/problems/longest-common-subsequence/

#include <bits/stdc++.h>
using namespace std;

#define solution_spaceOptimal

#ifdef solution_flatVector

class Solution
{
public:
    int longestCommonSubsequence(string text1, string text2)
    {
        int len1 = text1.size(), len2 = text2.size();
        vector<int> dp((len1 + 1) * (len2 + 1)); // +1 on both to enable indexing to string of length 0
        auto id = [&](int i, int j) -> int
        {
            return i * (len2 + 1) + j;
        };

        // Requirements already 0 filled

        // Main indexing is 1-indexing
        for (int i = 1; i <= len1; i++)
        {
            for (int j = 1; j <= len2; j++)
            {
                if (text1[i - 1] == text2[j - 1])
                    dp[id(i, j)] = dp[id(i - 1, j - 1)] + 1;
                else
                    dp[id(i, j)] = max(dp[id(i - 1, j)], dp[id(i, j - 1)]);
            }
        }

        return dp[id(len1, len2)];
    }
};

/*
1. std::string has overloaded operator[] and also iterators .begin() and .end() as member functions
2. Even for capture list [&] or [=], not all of the variables are captured only those which are odr-used inside the function are captured
3. [&] or [=] in lambdas capture the variables which exist at time of compiling the lambda i.e. before the line, not after. Note that only it needs to exist not necessarily defined (like if the lamda does c++; where c is a variable in the main function, then c needs to exist before lambda like even if just int c; then c can be initialized later and after initialization called, to actually increment c by 1)
*/

#endif

#ifdef solution_spaceOptimal

/*
Primary Idea:
for any dp[i][j] we just need dp[i-1][j-1], dp[i-1][j], dp[i][j-1], i.e. basically for any row i we are in we never need i-2 and so on, just row i and i-1 is what we gotta store
So, we store row i-1 in array prev and i in array curr for all iterations on i
*/

class Solution
{
public:
    int longestCommonSubsequence(string text1, string text2)
    {
        int len1 = text1.size(), len2 = text2.size();

        // Always keep DP width as the shorter string -> Better space complexity though time complexity remains same
        if (len2 > len1)
        {
            swap(text1, text2); // std::swap is O(1) for primitives, vector or string
            swap(len1, len2);
        }

        vector<int> prev(len2 + 1, 0), cur(len2 + 1, 0);

        for (int i = 1; i <= len1; i++)
        {
            for (int j = 1; j <= len2; j++)
            {
                if (text1[i - 1] == text2[j - 1])
                    cur[j] = prev[j - 1] + 1;
                else
                    cur[j] = max(prev[j], cur[j - 1]);
            }
            swap(prev, cur); // move to next row
        }

        return prev[len2];
    }
};

#endif
