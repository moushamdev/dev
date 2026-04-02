// Problem Link: https://cses.fi/problemset/task/1092

#include <bits/stdc++.h>
using namespace std;

/*
A sum S is even only if n is a multiple of 4 or if n+1 is a multiple of 4
    - If n is multiple of 4 then we have to grp as 1, 4, 5, 8, .... and 2,3, 6, 7, ....
    - If n is 3 mod 4 then we have to grp as 1, 2 and 3 and then in any grp insert like 4, 7, ... and 5, 6, ...
*/

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    if (n % 4 == 0)
    {
        cout << "YES\n";

        vector<int> arr1, arr2;

        for (int i = 1; i <= n; i++)
        {
            if (i % 4 == 0 || i % 4 == 1)
                arr1.emplace_back(i);
            else
                arr2.emplace_back(i);
        }

        cout << arr1.size() << '\n';
        for (const int &e : arr1)
            cout << e << ' ';
        cout << '\n';

        cout << arr2.size() << '\n';
        for (const int &e : arr2)
            cout << e << ' ';
        cout << '\n';
    }
    else if (n % 4 == 3)
    {
        cout << "YES\n";

        vector<int> arr1, arr2;

        arr1.emplace_back(1);
        arr1.emplace_back(2);
        arr2.emplace_back(3);

        for (int i = 4; i <= n; i++)
        {
            if (i % 4 == 0 || i % 4 == 3)
                arr1.emplace_back(i);
            else
                arr2.emplace_back(i);
        }

        cout << arr1.size() << '\n';
        for (const int &e : arr1)
            cout << e << ' ';
        cout << '\n';

        cout << arr2.size() << '\n';
        for (const int &e : arr2)
            cout << e << ' ';
        cout << '\n';
    }
    else
        cout << "NO\n";

    return 0;
}
