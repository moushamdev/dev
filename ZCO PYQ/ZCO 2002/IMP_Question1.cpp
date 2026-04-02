// Question 1

#include <bits/stdc++.h>
using namespace std;

constexpr int BASE = 10;

// To find 1/n precisely we simulate long division which could be done recursively but recursion depth will be too much if we do for larger n, so we use iterative method
// IMP: IN LONG DIVISION, THE REMAINDER FULLY DETERMINES THE FUTURE DIGITS, THE MOMENT THE REMAINDER REPEATS SO DOES THE DIGITS FROM THAT POINT TILL FORVER, OFC WE ARE GONNA PRINT THE RECURRING PART TWICE

/*
Simulation Process:
    1. Print "0." because 1/n < 1 (ofc handle n = 1 separately)
    2. Simulate long division digit by digit
    3. Store:
          a> digits after decimal
          b> first position where each remainder appear
    4. Stop when:
          a> remainder becomes 0 (terminating)
          b> remainder repeats (cycle found)
    5. If cycle
          a> print non-repeating part once
          b> print repeating part twice
*/

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    if (n == 1)
    {
        cout << "1\n";
        return 0;
    }
    // Print integer part
    cout << "0.";

    // Data structures we need
    unordered_map<int, int> pos; // We need to remember where each remainder first appeared, i.e. pos[remainder] = index in decimal digits
    vector<int> digits;          // Store decimal digits in insertion order

    // Initialize long division simulation
    int rem = 1 % n;
    int index = 0;

    // Operate the loop and then ending either due to finding rem in pos or rem = 0 will be handles outside while afterwards
    while (rem != 0 && pos.find(rem) == pos.end())
    {
        // NOTE: We have pos[1] to be index = 0 and then do index++ but that doesn't mean digits[0] will be 0 -> Just simulate how we actually do long division in mathematics
        // IMP: FOR THESE KIND OF THINGS, SIMULATE WITH EXAMPLE, LIKE: n = 3, so pos[1] = 0 and digits[0] = 3 and then rem is again 1 and we do 3 again not 0 it thus becomes 0.3333.....
        pos[rem] = index++;
        rem *= BASE;
        digits.push_back(rem / n);
        rem %= n;
    }

    if (!rem)
        for (int d : digits)
            cout << d;
    else
    {
        int start = pos[rem];
        // Cout the non recurring part
        for (int i = 0; i < start; i++)
            cout << digits[i];
        // Cout the recurring part twice
        for (int t = 0; t < 2; t++)
            for (int i = start; i < digits.size(); i++)
                cout << digits[i];
    }

    cout << '\n';
    return 0;
}
