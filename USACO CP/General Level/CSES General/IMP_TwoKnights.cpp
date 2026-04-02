// Problem Link: https://cses.fi/problemset/task/1072

#include <bits/stdc++.h>
using namespace std;

#define solution_mathematicalFormula

#ifdef solution_mathematicalRecursion

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    // Base cases
    cout << 0 << '\n';
    if (n >= 2)
        cout << 6 << '\n';
    if (n >= 3)
        cout << 28 << '\n';
    if (n >= 4)
        cout << 96 << '\n';

    long long prev = 96;
    for (int k = 5; k <= n; k++)
    {
        int new_cells = (k << 1) - 1;
        prev += (new_cells * 1LL * (k - 1) * (k - 1));    // one new, one old
        prev += (new_cells * 1LL * (new_cells - 1) >> 1); // both new
        // new attacks are 8k - 16 as => There are 2 new lines of sqaures formed, each line has k-4 squares each of which has 4 attacks, and plus remaining 4 squares total 10 attacks and there are 2 lines => 2(4(k - 4) + 10) but again the corner same in both lines get double counted so -2 and also same pair b/w 2 lines gets double counted so -2 so we have 2(4(k-4) + 10) - 2 - 2 = 8k - 16
        prev -= k - 2 << 3;
        cout << prev << '\n';
    }

    return 0;
}

#endif

#ifdef solution_mathematicalFormula

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    /*
    FORMULA DERIVATION:
        1. k^2 choose 2 is total no. of ways to choose 2 squares of the k^2 on a k by k board
        2. On a 2 by 3 block we have two attacking pairs (2 pairs of endpoints) and same for 3 by 2 block
        3. You can slide 2-high block into (k-1) vertical positions and 3-wide block into (k-2) horizontal positions
        4. So (k-1)(k-2) total no. of 2 by 3 and by symmetry 3 by 2 blocks and each block has 2 attacking pairs -> 4(k-1)(k-2) attacking pairs
        5. So, ans = (k^2 choose 2) - 4(k - 1)(k - 2)
    */

    for (int k = 1; k <= n; ++k)
        cout << ((k * k) * 1LL * (k * k - 1) >> 1) - ((k - 1) * 1LL * (k - 2) << 2) << '\n';

    return 0;
}

#endif
