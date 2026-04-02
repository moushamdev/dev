// Problem Link: https://codeforces.com/contest/2200/problem/A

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
        int n;
        cin >> n;

        int elt = 0, count = 0;
        while (n--)
        {
            int ai;
            cin >> ai;

            if (ai > elt)
            {
                elt = ai;
                count = 1;
            }
            else if (ai == elt)
                count++;
        }

        cout << count << '\n';
    }

    return 0;
}
