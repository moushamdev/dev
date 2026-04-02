// Problem Link: https://cses.fi/problemset/task/1071

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--)
    {
        int y, x;
        cin >> y >> x;
        if (y > x)
            if (y & 1)
                cout << (y - 1) * 1LL * (y - 1) + x;
            else
                cout << (y - 1) * 1LL * (y - 1) + (y << 1) - x;
        else
            if (x & 1)
                cout << (x - 1) * 1LL * (x - 1) + (x << 1) - y;
            else
                cout << (x - 1) * 1LL * (x - 1) + y;

        cout << '\n';
    }

    return 0;
}
