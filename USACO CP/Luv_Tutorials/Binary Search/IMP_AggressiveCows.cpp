// Problem Link: https://www.spoj.com/problems/AGGRCOW/

#include <bits/stdc++.h>
using namespace std;

#define solution_SIMPLER

#ifdef solution_USACO

template <class F>
int last_true(int lo, int hi, F &&f)
{
    // Invariant:
    //   1. for al i < lo, f(i) = true
    //   2. for all i >= hi, f(i) = false
    while (lo < hi)
    {
        int mid = lo + ((hi - lo) >> 1);
        if (f(mid))
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo - 1;
}

int main()
{
    // IMP: CASE IS A C++ KEYWORD, CAN'T BE USED AS VARIABLE NAME
    int test_case; // No. of test cases
    cin >> test_case;
    while (test_case--)
    {
        int N, C; // No. of stalls and no. of cows
        cin >> N >> C;
        vector<int> stalls(N);
        for (int &elt : stalls)
            cin >> elt;
        sort(stalls.begin(), stalls.end()); // Defensive Programming: sort

        cout << last_true(0, stalls[N - 1] - stalls[0] + 1, [&](int min_dist) -> bool
                          {
                            if (1LL * min_dist * (C-1) + 1LL * stalls[0] > stalls[N-1]) return false;
                            auto it = stalls.begin();
                            for (int i = 0; i < C - 1; i++) // IMP: COUNT THE COWS PROPERLY, YOU ALREADY IMPLICITLY PLACED A COW AT stalls[0] SO C-1 COWS TO BE PLACED NOT C
                            {
                                it = lower_bound(it + 1, stalls.end(), *it + min_dist); // IMP: PROPERLY THINK ABT THE RANGE, NOT it AS it ALREADY FILLED
                                if (it == stalls.end()) return C < 2;
                            }
                            return true; })
             << '\n';
    }
}

#endif

#ifdef solution_SIMPLER

const int N = 1e5 + 10;
int n, cows;
int positions[N];

bool canPlaceCows(int minDist)
{
    int lastPos = -1;
    int cows_ct = cows;
    for (int i = 0; i < n; ++i)
    {
        if (positions[i] - lastPos >= minDist || lastPos == -1)
        {
            cows_ct--;
            lastPos = positions[i];
        }
        if (cows_ct == 0)
            break;
    }
    return cows_ct == 0;
}

int main()
{
    int t;
    cin >> t;
    while (t--)
    {
        cin >> n >> cows;
        for (int i = 0; i < n; ++i)
            cin >> positions[i];
        sort(positions, positions + n);

        int lo = 0, hi = 1e9, mid;
        while (hi - lo > 1)
        {
            int mid = (lo + hi) / 2;
            if (canPlaceCows(mid))
                lo = mid;
            else
                hi = mid - 1;
        }
        if (canPlaceCows(hi))
            cout << hi << endl;
        else
            cout << lo << endl;
    }
}

#endif
