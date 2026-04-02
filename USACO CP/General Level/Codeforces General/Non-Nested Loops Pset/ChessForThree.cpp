#include <bits/stdc++.h>
using namespace std;

constexpr int NUM_PLAYERS = 3;

enum Players
{
    Alex = 1,
    Bob,
    Carl
};

bool playing[NUM_PLAYERS] = {true, true, false};

int main()
{
    int n;
    cin >> n;
    
    vector<Players> wins(n);
    for (Players& elt : wins)
    {
        int x;
        cin >> x;
        elt = static_cast<Players>(x);
    }
        
    for (size_t i = 0; i < wins.size(); i++)
    {
        int w = wins[i] - 1;
        if (!playing[w])
        {
            cout << "NO\n";
            return 0;
        }
        
        for (int j = 0; j < NUM_PLAYERS; j++)
        {
            if (!playing[j])
                playing[j] = true;
            else
            {
                if (j != w)
                    playing[j] = false;
            }
        }
    }
    
    cout << "YES\n";
    return 0;
}

/*
1. Handling enums in taking input from cin as well as indexing
*/
