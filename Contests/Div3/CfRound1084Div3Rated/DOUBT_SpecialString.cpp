// Problem Link: https://codeforces.com/contest/2200/problem/C

#include <bits/stdc++.h>
using namespace std;

bool check(string_view sv)
{
    int n = sv.size();

    if (n == 1)
        return false;

    else if (n == 2)
        if (sv[0] == sv[1])
            return true;
        else
            return false;

    else if (sv[0] == sv[1])
        return check(sv.substr(2));
    
    else
    {
        for (int i = n - 1; i > 0; i--)
            if (sv[i] == sv[0])
                if (i == n - 1)
                    return check(sv.substr(1, i - 1));
                else
                    return check(sv.substr(1, i - 1)) && check(sv.substr(i + 1));

        return false;
    }
}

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

        string s;
        cin >> s;

        if (check(s))
            cout << "YES\n";
        else
            cout << "NO\n";
    }

    return 0;
}
