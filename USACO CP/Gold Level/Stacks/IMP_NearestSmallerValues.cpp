// Problem Link: https://cses.fi/problemset/task/1645/

#include <bits/stdc++.h>
using namespace std;
 
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
 
    int n;
    cin >> n;
 
    stack<pair<int, int>> arr; // value, index
    arr.emplace(0, 0);
    for (int i = 1; i <= n; i++)
    {
        int elt;
        cin >> elt;
        while (!arr.empty() && arr.top().first >= elt)
            arr.pop();
        cout << arr.top().second << (i + 1 == n ? '\n' : ' ');
        arr.emplace(elt, i);
    }
 
    return 0;
}
