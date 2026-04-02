#include <bits/stdc++.h>
using namespace std;

int main()
{
    freopen("breedflip.in", "r", stdin);
freopen("breedflip.out", "w", stdout);

    int num; // No. of cows
    cin >> num;

    string expected, received;
    cin >> expected >> received;

    int count = 0;
    bool start = true;
    for (int i = 0; i < num; i++)
    {
        if (expected[i] == received[i] && start)
        {
            count++;
            start = false;
        }
        if (expected[i] != received[i] && !start)
            start = true;
    }
    if (expected[0] == received[0]) count--;
        if (expected[num-1] != received[num-1]) count++;

    cout << count << '\n';
    return 0;
}
