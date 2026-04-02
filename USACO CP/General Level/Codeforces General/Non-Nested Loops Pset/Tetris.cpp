#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n; // Number of columns
    int m; // Number of squares
    cin >> n >> m;
    
    vector<int> squares(n);
    for (int i = 0; i < m; i++)
    {
        int temp;
        cin >> temp;
        squares[temp-1]++;
    }
    
    int score = squares[0];
    for (size_t i = 0; i < squares.size(); i++)
        if (squares[i] < score)
            score = squares[i];
            
    cout << score << '\n';
    
    return 0;
}

/*
1. One liner if inside for can be written as one liner for
2. Don't blindly use range based loop, take into account the intended code carefully
*/
