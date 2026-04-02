#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n; // No. of groups of people
    int a; // No. of 1 seater tables
    int b; // No. of 2 seater tables
    cin >> n >> a >> b;
    
    vector<int> groups(n);
    for (int& elt : groups)
    {
        cin >> elt;
    }
    
    int denied = 0;
    
    int complete_one = 0; // No. of one seating table covered
    int complete_two = 0; // No. of two person table completely covered
    int partial_two = 0; // No. of two person table partially covered
    
    for (size_t i = 0; i < groups.size(); i++)
    {
        if (groups[i] == 1)
        {   
            if (partial_two)
            {
                complete_two++;
                partial_two--;
            }
            else if (complete_one < a)
                complete_one++;
            else if (complete_two < b)
                partial_two++;
            else
                denied++;
        }
        else if (complete_two + partial_two < b)
            complete_two++;
        else
            denied += 2;
    }
    
    cout << denied << '\n';
    return 0;
}

/*
1. For more than 2 states use int
2. Use '\n' for slightly lesser overhead
3. When short circuiting make sure that short circuiting is correct
*/
