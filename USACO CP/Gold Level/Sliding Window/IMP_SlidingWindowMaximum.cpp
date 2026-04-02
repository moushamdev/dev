// Problem Link: https://leetcode.com/problems/sliding-window-maximum/

#include <bits/stdc++.h>
using namespace std;

#define solution_dequeueIndices // Best for this problem

class Solution
{
public:
#ifdef solution_justVector // O(n.k)

    vector<int> maxSlidingWindow(vector<int> &nums, int k)
    {
        vector<int> res;
        res.reserve(nums.size() - k + 1);
        for (size_t i = 0, j = i + k - 1; j < nums.size(); i++, j++)
            res.emplace_back(*max_element(nums.begin() + i, nums.begin() + j + 1));
        return res;
    }

#endif

#ifdef solution_withMultiset // O(n log k) -> better than naive vector mainly as multiset maintains order and thus making sure getting max element is effcient every time

    vector<int> maxSlidingWindow(vector<int> &nums, int k)
    {
        multiset<int> s;
        vector<int> ret;
        for (int i = 0; i < k; i++)
        {
            s.insert(nums[i]);
        }
        for (int i = k; i < nums.size(); i++)
        {
            ret.push_back(*s.rbegin());
            s.erase(s.find(nums[i - k]));
            s.insert(nums[i]);
        }
        ret.push_back(*s.rbegin());
        return ret;
    }

#endif

#ifdef solution_dequeueIndices // O(n) -> Storing indices better than storing values as this is simpler and readable code as well as does well in terms of less overhead and better cache performance due to values can be larger numbers but indices small

    vector<int> maxSlidingWindow(vector<int> &nums, int k)
    {
        deque<int> dq; // stores indices
        vector<int> res;

        for (int i = 0; i < nums.size(); i++)
        {

            // Remove indices that are out of the current window
            if (!dq.empty() && dq.front() <= i - k)
                dq.pop_front();

            // Remove elements smaller than current from the back
            while (!dq.empty() && nums[dq.back()] < nums[i])
                dq.pop_back();

            // Add current index
            dq.push_back(i);

            // Start adding results once the first window is complete
            if (i >= k - 1)
                res.push_back(nums[dq.front()]);
        }

        return res;
    }

#endif

#ifdef solution_dequeueValues // O(n)

    vector<int> maxSlidingWindow(vector<int> &nums, int k)
    {
        deque<int> dq;
        vector<int> res;

        for (int i = 0; i < nums.size(); i++)
        {
            if (i >= k - 1 && !d.empty() && d.front() == nums[i - k + 1])
            {
                d.pop_front();
            }

            while (!dq.empty() && dq.back() < nums[i])
                dq.pop_back();

            dq.push_back(nums[i]);

            if (i >= k - 1)
                res.push_back(dq.front());
        }

        return res;
    }

#endif

#ifdef solution_stack // O(n) amortized

    // We need a queue that supports O(1) max query; implemented using two stacks
    struct MaxQueue
    {
        // Queue = 2 stacks [CP Trick] : IMPORTANT NOTE -> I have stacks s1 and s2 and now what we do is store elements in stack s1 until we reach till k indices making a valid window and then find the max in there ad then transfer to next stak and pop and then go on popping every time and update the max and then again transfer when empty and so on
        stack<pair<int, int>> s1, s2; // value, max so far will be stored

        // I need 3 functions with the stack, add an element at the back (enqueue), remove an element from the front (dequeue) and get max
        void enqueue(int x)
        {
            // new element always goes to s1 never s2 and each elt of s1 is a pair  i.e. value, max
            int curMax;
            if (s1.empty())
                curMax = x;
            else
                curMax = max(x, s1.top().second);

            s1.emplace(x, curMax);
        }

        // In our desgin front lives in s2 so removal occurs from s2
        // Note: We need to handle the case for s2 being empty too
        void dequeue()
        {
            if (s2.empty())
            {
                while (!s1.empty())
                {
                    int val = s1.top().first;
                    s1.pop();

                    int curMax;
                    if (s2.empty())
                        curMax = val;
                    else
                        curMax = max(val, s2.top().second);

                    s2.emplace(val, curMax);
                }
            }
            s2.pop();
        }

        // To get the max we just return the max of s1 and s2 but we need to handle edge cases of both or one being empty
        int get_max()
        {
            if (s1.empty())
            {
                if (s2.empty())
                    return INT_MIN; // Just to make the container generic and safe, for the particular question this never gets called
                else
                    return s2.top().second;
            }
            else if (s2.empty())
                return s1.top().second;

            return max(s1.top().second, s2.top().second);
        }
    };

    vector<int> maxSlidingWindow(vector<int> &nums, int k)
    {
        vector<int> res; // To store the answers
        MaxQueue q;

        // Build the first window
        for (int i = 0; i < k; i++)
            q.enqueue(nums[i]);
        res.emplace_back(q.get_max());

        // Sliding loop
        for (int i = k; i < nums.size(); i++)
        {
            q.dequeue();
            q.enqueue(nums[i]);
            res.emplace_back(q.get_max());
        }

        return res;
    }

#endif
};
