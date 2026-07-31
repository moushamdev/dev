// Problem Link: https://cses.fi/problemset/task/1621

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> arr(n);
    for (int &elt : arr)
        cin >> elt;
    sort(arr.begin(), arr.end());

    int ct = 1;
    for (int i = 1; i < n; i++)
        if (arr[i] != arr[i-1])
            ct++;

    cout << ct;
    return 0;
}
