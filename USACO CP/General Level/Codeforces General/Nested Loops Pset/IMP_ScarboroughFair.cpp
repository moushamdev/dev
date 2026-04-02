#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n; // Size of string
    int m; // No. of operations
    string s;
    cin >> n >> m >> s;
    
    for (int i = 0, l, r; i < m; i++)
    {
        char c1, c2;
        cin >> l >> r >> c1 >> c2;
        for (int j = l - 1; j < r; j++)
            if (s[j] == c1)
                s[j] = c2;
    }
    
    cout << s << '\n';
    
    return 0;
}


// Segment tree solution to be written

/*
1. char *str = "Hello" is immutable but char str[] = "Hello" is mutable
2. std::string is mutable;
3. We can declare (as well as initialize) multiple variables at once as int m = 0, n = 1;
4. Use transformation arrays if required like vector<vector<char>> transform(size, vector<char>(size_of_size));
*/
