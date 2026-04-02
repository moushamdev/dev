// Problem Link: https://www.hackerearth.com/problem/algorithm/monk-and-his-father-93b639f4/

#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--)
    {
        long long P;
        cin >> P;
        /*
        Lets say we have x1 dollars firstly then we have from father more x1 thus having 2(x1) and then we have lets say x2 from god and thus
        father guves 2(2(x1) + x2) i.e. (2^2)x1 + 2(x2) and so on it goes on till (2^n)x1 + (2^(n-1))x2 + ..... + 2(xn) + x(n+1) the last x(n+1)
        will be there only if required like for P = 1, no need of any doubling.
        Here best case all of x1, x2, .... will be all 1 or 0 because lets say instead one of them is 2 then instead we can add days, so them
        being 1 or 0 is fine, and for 3 = xi we can instead have 1xi + 2x(i+1) so basically we need no. of set bits of P.
        */
        cout << __builtin_popcountll(P) << '\n';
    }

    return 0;
}
