#include <bits/stdc++.h>
using namespace std;
 
int main()
{
    int n;
    cin >> n; // Number of planes
    
    vector<int> loves(n); // Loves of planes with plane 1 loving loves[1] and so on, i.e. start from 1
    for (int& elt : loves)
    {
        cin >> elt;
    }
    
    for (size_t i = 0; i < loves.size(); i++)
    {
        if (loves[loves[loves[i] - 1] - 1] == i + 1)
        {
            cout << "YES\n";
            return 0;
        }
    }
    
    cout << "NO\n";
    return 0;
}

/*
1. Make sure to use ==, &&, || and not = or so in comparison
*/
