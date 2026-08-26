// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=783

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("billboard.in", "r", stdin);
    freopen("billboard.out", "w", stdout);

    int lawnmower_x1, lawnmower_y1, lawnmower_x2, lawnmower_y2;
    cin >> lawnmower_x1 >> lawnmower_y1 >> lawnmower_x2 >> lawnmower_y2;
    int cow_x1, cow_y1, cow_x2, cow_y2;
    cin >> cow_x1 >> cow_y1 >> cow_x2 >> cow_y2;

    int lawnmower_h = lawnmower_y2 - lawnmower_y1, lawnmower_w = lawnmower_x2 - lawnmower_x1;
    // int cow_h = cow_y2 - cow_y1, cow_w = cow_x2 - cow_x1;

    if ((((cow_x1 > lawnmower_x1) || (cow_x2 < lawnmower_x2)) && ((cow_y1 > lawnmower_y1) || (cow_y2 < lawnmower_y2))) ||
        (!((cow_x1 > lawnmower_x1) || (cow_x2 < lawnmower_x2)) && ((cow_y1 > lawnmower_y1) && (cow_y2 < lawnmower_y2))) ||
        (((cow_x1 > lawnmower_x1) && (cow_x2 < lawnmower_x2)) && !((cow_y1 > lawnmower_y1) || (cow_y2 < lawnmower_y2))))
        cout << lawnmower_h * lawnmower_w << '\n';

    else if (!((cow_x1 > lawnmower_x1) || (cow_x2 < lawnmower_x2)) && !((cow_y1 > lawnmower_y1) || (cow_y2 < lawnmower_y2)))
        cout << 0 << '\n';

    else if (!((cow_x1 > lawnmower_x1) || (cow_x2 < lawnmower_x2)) && ((cow_y1 > lawnmower_y1) && !(cow_y2 < lawnmower_y2)))
        cout << lawnmower_w * (cow_y1 - lawnmower_y1) << '\n';
    else if (!((cow_x1 > lawnmower_x1) || (cow_x2 < lawnmower_x2)) && (!(cow_y1 > lawnmower_y1) && (cow_y2 < lawnmower_y2)))
        cout << lawnmower_w * (lawnmower_y2 - cow_y2) << '\n';
    else if ((!(cow_x1 > lawnmower_x1) && (cow_x2 < lawnmower_x2)) && !((cow_y1 > lawnmower_y1) || (cow_y2 < lawnmower_y2)))
        cout << lawnmower_h * (lawnmower_x2 - cow_x2) << '\n';
    else if (((cow_x1 > lawnmower_x1) && !(cow_x2 < lawnmower_x2)) && !((cow_y1 > lawnmower_y1) || (cow_y2 < lawnmower_y2)))
        cout << lawnmower_h * (cow_x1 - lawnmower_x1) << '\n';

    return 0;
}
