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
        long long A, B, cA, cB, fA;
        cin >> A >> B >> cA >> cB >> fA;

        if (cB)
        {
            A += (B / cB) * cA;
            B %= cB;
        }

        long long req = fA - A;
        if (req > 0)
        {
            if (cA >= cB)
                cout << req << '\n';
            else
                cout << ((unsigned long long)ceil((double)req / cA) * cB) - B << '\n';
        }
        else
            cout << 0 << '\n';
    }

    return 0;
}
