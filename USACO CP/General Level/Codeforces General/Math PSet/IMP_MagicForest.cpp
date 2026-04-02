// Problem Links: https://codeforces.com/problemset/problem/922/B

#include <bits/stdc++.h>
using namespace std;

/*
IMP: DON'T THINK ON HOW TO FIND TRIPLES SUCH THAT a ^ b = c INSTEAD ITERATE OVER a AND b AND FOR EACH PAIR (a, b) FIND C AND CHECK IF SATISFIES
     SO WE HAVE O(N^2) WHICH SUFFISES FOR GIVEN CONSTRAINTS OF N <= 2500

1. a + b = (a ^ b) + 2(a & b)
     => a + b = c + 2(a & b)
2. So for a + b > c we need (a & b) > 0
3. So for any pair of (a, b) we need to check the following conditions:
     i. (a & b) > 0
     ii. c >= b
     iii. c <= n
*/

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    long long count = 0;
    for (int a = 1; a <= n; a++)
        for (int b = a; b <= n; b++)
            if ((a & b) > 0)
            {
                int c = a ^ b;
                if (c >= b && c <= n)
                    count++;
            }

    cout << count << '\n';
    return 0;
}
