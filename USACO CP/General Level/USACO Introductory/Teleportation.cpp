// Problem Link: https://usaco.org/index.php?page=viewproblem2&cpid=807

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("teleport.in", "r", stdin);
    freopen("teleport.out", "w", stdout);

    int a, b; // needs to be moved from a to b
    int x, y; // teleporter from x to y
    cin >> a >> b >> x >> y;

    cout << min({abs(a -  b), abs(a - x) + abs(b - y), abs(a - y) + abs(b - x)}); // for more than 2 elts in min/ma use {}
    return 0;
}
