// Problem Link: https://cses.fi/problemset/task/1690/

#include <bits/stdc++.h>
using namespace std;

constexpr int n_MAX(20);
constexpr int m_MAX(n_MAX *n_MAX);
constexpr int M((int)1e9 + 7);
constexpr int MASK_MAX = 1 << n_MAX;

long long dp[n_MAX * MASK_MAX]; // dp[mask][i] represents number of completed paths that have already visited exactly the subset represented by mask cities and currently at city i..... Here bitmask is used as lets say 101 syas city 0 and 2 is visited and not 1 and mask = 0b101 = 5
int id(int x, int y)
{
    return x * n_MAX + y;
}

vector<int> come_from[n_MAX]; // each element is a vector as we don't know indegree of each city
// come_from[i] = all cities j such that j -> i exists

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, m;
    cin >> n >> m;
    for (int i = 0; i < m; i++)
    {
        int source, dest;
        cin >> source >> dest;
        source--;
        dest--;
        come_from[dest].emplace_back(source);
    }

    dp[id(1, 0)] = 1;
    int mask_max = 1 << n;
    for (int mask = 3; mask < mask_max; mask++)
    {
        if (mask & 1) // we need to start with first city so first city must be marked 1
        {
            if (mask & (mask_max >> 1) && mask != (mask_max)-1) // NOTE: The last city is to be ended with not visited by in between, and mask should be (1 << n) - 1 for it as in question it states each city has to be visited exactly once
                continue;

            for (int end = 0; end < n; end++)
            {
                if (mask & (1 << end)) // it only makes sense to end at a city if it is marked 1 in bitmask
                {
                    int prev_mask = mask ^ (1 << end); // remove end from the mask
                    for (int elt : come_from[end])     // cities from which we can get to city end
                        if (prev_mask & (1 << elt))    // previous city must be part of prev_mask
                        {
                            dp[id(mask, end)] += dp[id(prev_mask, elt)];
                            dp[id(mask, end)] %= M;
                        }
                }
            }
        }
    }

    cout << dp[id(mask_max - 1, n - 1)];
    return 0;
}
