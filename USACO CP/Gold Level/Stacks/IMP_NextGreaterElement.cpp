// Problem Link: https://leetcode.com/problems/next-greater-element-i/description/

#include <bits/stdc++.h>
using namespace std;

#define solution_main

#ifdef solution_main

class Solution
{
public:
    vector<int> nextGreaterElement(vector<int> &nums1, vector<int> &nums2)
    {
        unordered_map<int, int> ans;
        stack<int> st;
        for (size_t i = nums2.size(); i-- > 0;)
        {
            while (!st.empty() && nums2[i] >= st.top())
                st.pop();
            ans.emplace(nums2[i], (st.empty() ? -1 : st.top()));
            st.emplace(nums2[i]);
        }

        vector<int> res;
        res.reserve(nums1.size());
        for (const int &i : nums1)
            res.emplace_back(ans[i]);

        return res;
    }
};

#endif

#ifdef solution_FromBeginIterator

class Solution
{
public:
    vector<int> nextGreaterElement(vector<int> &nums1, vector<int> &nums2)
    {
        unordered_map<int, int> ans;
        stack<int> st;
        for (size_t i = 0; i < nums2.size(); i++)
        {
            while (!st.empty() && nums2[i] > st.top())
                ans.emplace(st.top(), nums2[i]);
            st.emplace(nums2[i]);
        }

        while (!st.empty())
        {
            ans.emplace(st.top(), -1);
            st.pop();
        }

        vector<int> res;
        res.reserve(nums1.size());
        for (const int &i : nums1)
            res.emplace_back(ans[i]);

        return res;
    }
}

#endif

/*
1. IMP: size_t is unsigned so for reverse loop use int as when in reverse loop i becomes 0 and then i-- then it is not negative but a huge positive value => infinite loop or do: for (size_t i = nums2.size(); i-- > 0; )
*/
