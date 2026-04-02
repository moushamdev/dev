#define into_equal

#include <bits/stdc++.h>
using namespace std;

constexpr int participants = 6;
constexpr int team_size = participants / 2; // = 3

int main()
{
    int scores[participants];
    int total = 0;
    for (int p = 0; p < participants; p++)
    {
        cin >> scores[p];
        total += scores[p];
    }
    
    for (int i = 0;  i < participants - team_size + 1; i++)
    {
        for (int j = i + 1; j < participants - team_size + 2; j++)
        {
            for (int k = j + 1; k < participants - team_size + 3; k++)
            {
                if ((scores[i] + scores[j] + scores[k]) * 2 == total)
                {
                    cout << "YES\n";
                    return 0;
                }
            }
        }
    }
    
    cout << "NO\n";
    return 0;
}

/*
1. Read the question carefully
2. Use total sum it is beneficial
3. Nested loop from i = 0 to n which nests j = i to n+1 and so on....
*/



#ifndef into_equal

#include <bits/stdc++.h>
using namespace std;

constexpr int participants = 6;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    multiset<int, greater<int>> scores;
    for (int i = 0; i < participants; i++)
    {
        int x;
        cin >> x;
        scores.insert(x);
    }
    
    int score1 = 0, score2 = 0;
    for (const int& elt : scores)
    {
        if (score1 == score2 || score1 < score2)
            score1 += elt;
        else
            score2 += elt;
    }
    
    if (score1 == score2)
        cout << "YES\n";
    else
        cout << "NO\n";
        
    return 0;
}

#endif

/*
1. std::greater<int> in <functional> can be passed into multiset (or map, multimap, set)
*/
