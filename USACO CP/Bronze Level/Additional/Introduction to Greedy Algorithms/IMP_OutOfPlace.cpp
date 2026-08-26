// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=785

#include <bits/stdc++.h>
using namespace std;

#define SOLUTION_SIMPLE

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("outofplace.in", "r", stdin);
    freopen("outofplace.out", "w", stdout);

    int N;
    cin >> N;

#ifdef SOLUTION_ERROR_PRONE

    vector<int> heights;
    heights.reserve(N);
    int prev2prev = -1;
    int prev = -1;
    int bessie_ind = -1; // index (0-based)
    int bessie_val = -1;

    /*
CAVEATS:
    1. Lets say we simply find the location where there is a reduction in heights

    Examples:

       if input array is 1 2 2 5 12 7 7 here if u check the element which decreased thne it outputs bessie as 7 but bessie is 12
          NEED lower_bound

       if input array is 1 2 2 5 1 8 12 here if you check element frm which decreased then it outputs 5 while bessie is 1
          NEED upper_bound
*/

    for (int i = 0; i < N; i++)
    {
        int k;
        cin >> k;

        // Very much intricate and needs debugging
        if (prev > k)
            bessie_ind = i, bessie_val = k;
        else if (prev2prev > k)
        {
            bessie_ind = i - 2, bessie_val = heights[i - 2], heights[i - 2] = prev;
            heights.emplace_back(k);
        }
        else
            heights.emplace_back(k);

        prev2prev = prev;
        prev = k;
    }

    if (bessie_ind == -1)
    {
        cout << 0 << '\n';
        return 0;
    }

    int after;
    if ((bessie_ind < heights.size()) && heights[bessie_ind] < bessie_val)
        after = distance(heights.begin(), lower_bound(heights.begin(), heights.end(), bessie_val));
    else
        after = distance(heights.begin(), upper_bound(heights.begin(), heights.end(), bessie_val));
    int prev_e = -1, ct = 0;

    for (int i = min(after, bessie_ind); i < max(after, bessie_ind); i++)
        if (heights[i] != prev_e)
        {
            ct++;
            prev_e = heights[i];
        }

    cout << ct << '\n';

#endif

#ifdef SOLUTION_SIMPLE
    
    /*
    NORMAL E.G.: 1 2 3 4 5 6 is original
                 1 2 6 3 4 5 is bessie moved
                 So compare both frm index 2 to 5 we have the issue and needs to swap out of which one is bessie itself => mismatch - 1

    DUPLICATE E.G.: even if array has duplicates like 1 2 4 4 5 3
                                            sorted is 1 2 3 4 4 5
                                    Clearly one  oevrlap still leaving correct no. of mismatches
    */
    vector<int> heights(N);
    for (int &h : heights)
        cin >> h;

    vector<int> heights_sorted(heights);
    sort(heights_sorted.begin(), heights_sorted.end());

    int out = 0;
    for (int i = 0; i < N; i++)
        if (heights[i] != heights_sorted[i])
            out++;

    cout << out - 1 << '\n';

#endif

    return 0;
}
