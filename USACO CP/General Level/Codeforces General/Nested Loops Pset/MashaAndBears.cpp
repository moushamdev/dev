#include <bits/stdc++.h>
using namespace std;

#define IMPOSSIBLE -1

int main()
{
    int v1, v2, v3, vm;
    cin >> v1 >> v2 >> v3 >> vm;
    
    if (vm >= v2 || vm > v3 * 2 || v3 > vm * 2)
        cout << IMPOSSIBLE << '\n';
    else
    {
        cout << (v1 > vm * 2 + 1 ? v1 : vm * 2 + 2) << " \n"
             << (v2 > vm * 2 ? v2 : vm * 2 + 1) << " \n"
             << max(v3, vm) << '\n';
    }
    return 0;
}

/*
1. Revise operator precedence
2. Make sure to format output correctly and thoroughly check with outputs provided on sample test cases
3. Write variable names either properly or write meanings in comments
4. Handle constraints carefully
*/
