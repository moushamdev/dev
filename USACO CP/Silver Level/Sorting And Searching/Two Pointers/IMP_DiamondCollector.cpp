// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=643

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("diamond.in", "r", stdin);
    freopen("diamond.out", "w", stdout);

    int N, K;
    cin >> N >> K;

    vector<int> diamonds(N);
    for (int &diamond : diamonds)
        cin >> diamond;
    sort(diamonds.begin(), diamonds.end());

    /* IMP: This problem is a mixture of 2 pointer and prefix sum approach,
       the main display identification is 2 pointer and for each display,
       we wanna know the best possible display to its left
       so we need maintain it using a prefix type approach
       But we cant make it alongside 2 pointer as then we can update best_left[r] but we need to update best_left of all frm start to r not jst r */

    vector<int> len(N, 1); // we store best display lengths ending at position i at len[i]
    int start = 0,
        r = start + 1;

    int res = 0;
    while (start < N)
    {
        int ref = diamonds[start];
        int keep = r - start;
        while ((r < N) && (diamonds[r] - ref <= K))
        {
            r++;
            // IMP: update len for every r we are crossing as otherwise we cros certain r's without validating them in len
            keep = r - start; // r is already exclusive as after last inclusive we incremeneted it by 1
            len[r - 1] = max({len[r - 1], len[r - 2], keep}); // IMP: len[r-1] may be updated mutliple times as with different starts, r can be same so make sure in max init list len[r-1] is also there not jst len[r-2] and keep
        }

        if (start > 0)
            res = max(res, len[start - 1] + keep);
        else
            res = max(res, keep);

        start++;
    }

    cout << res << '\n';
    return 0;
}
