/*


PROBLEM STATEMENT: TWO SUM - ALL UNIQUE PAIRS:

You are given an integer array nums of length n and an integer target.
Your task is to find all unique pairs of values (a, b) such that:
a + b = target
Each element can be used at most once per pair
The pair (a, b) is considered the same as (b, a)
The output must not contain duplicate pairs
Return all such pairs in any order.


INPUT:

Integer n — size of the array
Integer target
Array nums of n integers


OUTPUT:

A list of unique pairs (a, b) where,
a + b = target
and a ≤ b


CONSTRAINTS:

1 ≤ n ≤ 2 × 10^5
-10^9 ≤ nums[i] ≤ 10^9
Time limit: 1 second


*/

// For all unique pairs (of values), two pointer has better algorithmic robustness and thus preferred among competitive programmers

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, t; // Size of the array and target
    cin >> n >> t;

    vector<int> nums(n);
    for (int &elt : nums)
        cin >> elt;
    sort(nums.begin(), nums.end());

    int l = 0, r = n - 1;
    long long sum = 1LL * nums[l] + nums[r];
    while (l < r)
    {
        if (sum < t)
            l++;
        else if (sum > t)
            r--;
        else
        {
            cout << nums[l] << ", " << nums[r] << '\n';
            int lv = nums[l], rv = nums[r];
            while (l < r && nums[l] == lv)
                l++;
            while (l < r && nums[r] == rv)
                r--;
            // IMP: LOOP FOR BOTH LEFT POINTER AND RIGHT POINTER TO AVOID DUPLICATE PRINTS
        }
        sum = nums[l] + nums[r];
    }
}

/*
1. Use long long even for +-1e9 as for defensive programming
*/
