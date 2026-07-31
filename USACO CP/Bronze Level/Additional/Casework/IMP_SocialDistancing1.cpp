// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=1035

#include <bits/stdc++.h>
using namespace std;

#define SOLUTION_GENERIC

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("socdist1.in", "r", stdin);
    freopen("socdist1.out", "w", stdout);

    int N;
    cin >> N;

    vector<int> dist;
    dist.reserve(N); // SHOULD I?
    int last = -1;
    int rem_b = 0, rem_e = 0; // no. of 0s in begin and end
    for (int i = 0; i < N; i++)
    {
        char c;
        cin >> c;

        if (c == '1')
        {
            if (rem_b == -1)
                rem_b = i;

            if (last != -1)
                dist.emplace_back(i - last - 1);

            last = i;
        }
        else if (i == 0)
            rem_b = -1;
    }

    /*
    IMP: FOR THESE KIND OF PROBLEMS MAKE SURE TO MAKE RIGROUS CASEWORKS:

        a.  the cows are at some end (left or right)
            paired with anothe rin some middle

        b. the cows are at some end
           with other at another

        c. the cows are both at some middle

        d. the cows are forming 3 divisions of the same gap --> IMP: I SKIPPED IT EARLIER -> fixed by sub
    */

    if (last != N - 1)
        rem_e = N - 1 - last;
    if (last == -1)
        rem_b = 0;

    int min_dist = INT_MAX, max1 = max(rem_b, rem_e) - 1, max2 = min(rem_b, rem_e) - 1;
    int sub = -1;
    for (int i = 0, end = dist.size(); i < end; i++)
    {
        int elt = dist[i];
        min_dist = min(min_dist, elt); // Has to be before operarting on elt --> IMPLEMENTATION SILLY MISTAKE

        if (sub < (elt / 3))
        {
            sub = elt / 3 - 1;
            if ((elt % 3) == 2)
                sub++;
        }

        if (elt % 2)
            elt >>= 1;
        else
            elt = (elt >> 1) - 1;

        if (elt > max1)
            max2 = max1, max1 = elt;
        else
            max2 = max(max2, elt);
    }

    if (last == -1)
        min_dist = N - 2;

    else
    {
        if (max1 > 0)
        {
            if (max1 % 2)
                max1 >>= 1;
            else
                // IMPLEMENTATION SILLY MISTAKE -> for -1 make sure the v - 1 i.e. v aint 0 (generally obv acc to problem)
                max1 = (max1 >> 1) - 1;
        }

        min_dist = min(min_dist, max({max1, max2, sub}));
    }

    cout << min_dist + 1 << '\n'; // Not min_dist as min_dist is no. of 0s as is convenient to calculate but ans is 1 more than that --> IMPLEMENTATION SILLY MISTAKE
    return 0;
}
