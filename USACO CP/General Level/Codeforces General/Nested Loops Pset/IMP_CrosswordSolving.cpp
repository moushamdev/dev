#include <iostream>
using namespace std;

int main()
{
    int n, m;
    string s, t;
    cin >> n >> m >> s >> t;
    
    int min = n;
    int min_index = 0;
    for (int i = 0; i < m - n + 1; i++)
    {
        int count = 0;
        for (int j = i; j < i + n; j++)
            if (t[j] != s[j-i])
                count++;
        if (count < min)
        {
            min = count;
            min_index = i;
        }
    }
    
    cout << min << '\n';
    
    for (int i = 0; i < n; i++)
        if (t[i + min_index] != s[i])
            cout << i + 1 << ' ';
            
    return 0;
}

/*
1. Consider time complexity carefully
*/
