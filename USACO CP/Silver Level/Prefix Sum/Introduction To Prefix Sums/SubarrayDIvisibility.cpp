// Problem Link: https://cses.fi/problemset/task/1662
 
#include <bits/stdc++.h>
using namespace std;
 
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
 
    int n;
    cin >> n;
 
    int pref = 0;
    unordered_map<int, int> ct;
    ct[0]++;
    long long sub = 0;
 
    for (int i = 0; i < n; i++)
    {
        int a;
        cin >> a;
 
        pref += a;
        pref = (pref % n + n) % n;
        
        auto it = ct.find(pref);
        if (it != ct.end())
            sub += it->second;
 
        ct[pref]++;
    }
 
    cout << sub << '\n';
    return 0;
}
