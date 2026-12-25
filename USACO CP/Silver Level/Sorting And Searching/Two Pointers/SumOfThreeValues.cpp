// Problem Link: https://cses.fi/problemset/task/1641

#include <bits/stdc++.h>
using namespace std;

#define IMP "IMPOSSIBLE\n"

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, x;
    cin >> n >> x;

    vector<pair<int, int>> array_elts(n);
    for (int i = 0; i < n; i++)
    {
        cin >> array_elts[i].first;
        array_elts[i].second = i + 1;
    }
    sort(array_elts.begin(), array_elts.end());

    for (int i = 0; i < n; i++)
    {
        int l = i + 1, r = n - 1;

        while (l < r)
        {
            const long long sum = array_elts[r].first + array_elts[i].first + array_elts[l].first;

            if (sum == x)
            {
                cout << array_elts[i].second << ' ' << array_elts[l].second << ' ' << array_elts[r].second << '\n';
                return 0;
            }
            else if (sum < x)
                l++;
            else
                r--;
        }
    }

    cout << IMP;
    return 0;
}
