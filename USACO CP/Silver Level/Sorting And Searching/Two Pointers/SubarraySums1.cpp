// Problem Link: https://cses.fi/problemset/task/1660

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, x;
    cin >> n >> x;

    vector<int> arr(n);
    for (int &elt : arr)
        cin >> elt;

    int l = 0, r = 0;
    long long sum = 0, ct = 0;
    while (r < n)
    {
        r++;

        sum += arr[r - 1];
        while ((sum > x) && (l <= r))
        {
            sum -= arr[l];
            l++;
        }
        if (sum == x)
            ct++;
    }

    cout << ct << '\n';
    return 0;
}
