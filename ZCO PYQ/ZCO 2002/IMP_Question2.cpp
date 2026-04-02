// Question 2

#include <bits/stdc++.h>
using namespace std;

constexpr int DEFENSIVE_CONST = 5;
constexpr int N_MAX = 1e4;
float a[N_MAX + DEFENSIVE_CONST];
int p[N_MAX + DEFENSIVE_CONST];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    for (int i = 0; i < n; i++)
        cin >> a[i];
    for (int i = 0; i < n; i++)
        cin >> p[i];

    // Best approch is to repeatedly process each cycle in the permutation
    for (int i = 0; i < n; i++)
    {
        if (p[i] == -1)
            continue;

        // Save temporary values that otherwise would be lost
        int cur_index = i;
        double original_value = a[i];
        // IMP: WHEN YOU DON'T KNOW WHERE THE CONDITION WILL BE FALSE CONCRETELY USE while(true) AND BREAK MANUALLY INSIDE BUT MAKE SURE IT SURELY TERMINATES
        while (true)
        {
            int next = p[cur_index];
            p[cur_index] = -1;

            if (next == i)
            {
                a[cur_index] = original_value;
                break;
            }

            a[cur_index] = a[next];
            cur_index = next;
        }
    }

    // Formatting at once -> NOTE
    for (int i = 0; i < n; i++)
    {
        if (i)
            cout << ", ";
        cout << a[i];
    }
    cout << '\n';

    return 0;
}
