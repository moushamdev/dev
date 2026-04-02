// Problem Link: https://leetcode.com/problems/subsets/description/

#include <bits/stdc++.h>
using namespace std;

#define solution_bitmasking

#ifdef solution_recursion

class Solution
{
public:
    vector<vector<int>> power_set;

    void generate_subsets(vector<int> &subset, vector<int> &set, int index)
    {
        power_set.push_back(subset);

        if (subset.size() == set.size())
            return;

        for (int i = index; i < set.size(); i++)
        {
            subset.push_back(set[i]);
            generate_subsets(subset, set, i + 1);
            subset.pop_back();
        }
    }

    vector<vector<int>> subsets(vector<int> &nums)
    {
        vector<int> subset;
        generate_subsets(subset, nums, 0);

        return power_set;
    }
};

#endif

#ifdef solution_bitmasking

class Solution
{
public:
    vector<vector<int>> subsets(vector<int> &nums)
    {
        int size = 1 << nums.size();
        vector<vector<int>> res(size);
        for (int i = 0; i < size; i++)
            for (int j = 0; j < nums.size(); j++)
                if ((i & (1 << j)) != 0)
                    res[i].push_back(nums[j]);
        return res;
    }
};

#endif

#ifdef solution_bitset

class Solution
{
public:
    vector<vector<int>> subsets(vector<int> &nums)
    {
        int n = nums.size();
        vector<vector<int>> output;
        for (int i = pow(2, n); i < pow(2, n + 1); ++i)
        {
            // generate bitmask, from 0..00 to 1..11
            string bitmask = bitset<32>(i).to_string().substr(32 - n);
            // append subset corresponding to that bitmask
            vector<int> curr;
            for (int j = 0; j < n; ++j)
            {
                if (bitmask.at(j) == '1')
                    curr.push_back(nums[j]);
            }
            output.push_back(curr);
        }
        return output;
    }
};

#endif

#ifdef solution_cascading

class Solution
{
public:
    vector<vector<int>> subsets(vector<int> &nums)
    {
        vector<vector<int>> output;
        output.push_back({});
        for (int num : nums)
        {
            vector<vector<int>> newSubsets;
            for (vector<int> curr : output)
            {
                vector<int> temp = curr;
                temp.push_back(num);
                newSubsets.push_back(temp);
            }
            for (vector<int> curr : newSubsets)
            {
                output.push_back(curr);
            }
        }
        return output;
    }
};

#endif
