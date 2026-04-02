#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    string s;
    cin >> s;
    
    unsigned long long totalQ = 0;
    for (const char& c : s)
        if (c == 'Q') totalQ++;
    
    unsigned long long leftQ = 0;
    unsigned long long ans = 0;
    for (const char& c : s)
    {
        if (c == 'Q')
        {
            leftQ++;
            totalQ--;
        }
        else if (c == 'A')
            ans += leftQ * totalQ;
    }
    
    cout << ans << '\n';
    
    return 0;
}

/*
1. Range based loops on strings
2. Use combinatorics and counting over looping raw iterations
*/


#ifdef false

#include <bits/stdc++.h>
using namespace std;

int main()
{
    string s;
    cin >> s;
    
    int count = 0;
    for (size_t i = 0, n = s.size(); i < n; i++)
        if (s[i] == 'Q')
            for (size_t j = i + 1; j < n; j++)
                if (s[j] == 'A')
                    for (size_t k = j + 1; k < n; k++)
                        if (s[k] == 'Q')
                            count++;
                            
    cout << count << '\n';
    
    return 0;
}

#endif
