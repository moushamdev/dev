#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n; // 2 <= n (no. of days) <= 100
    string s; // S -> Seattle and F -> San francisco and S to F is good
    cin >> n >> s;
    
    int SF = 0;
    int FS = 0;
    for (size_t i = 0; i < s.size() - 1; i++)
    {
        if (s[i] == 'S')
        {
            if (s[i+1] == 'F')
                SF++;
        }
        else if (s[i+1] == 'S')
            FS++;
    }
    
    if (SF > FS)
        cout << "YES\n";
    else
        cout << "NO\n";
        
    return 0;
}

/*

1. RESERVE HELPS IN:
        string s;
        s.reserve(n);
        for (int i = 0; i < n; i++) {
            char c;
            cin >> c;
            s.push_back(c);}
    NOT OTHERWISE

2. ios::sync_with_stdio(false); has its own setup cost and this & cin.tie(nullptr) makes difference for large inputs

3. +- 20ms is common in running programs

*/
