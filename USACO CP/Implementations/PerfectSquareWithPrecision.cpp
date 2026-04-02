#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    double num, precision;
    cout << "Number input: " << flush;
    cin >> num;
    if (num < 0) {
        cout << "Square root not defined for negative numbers\n";
        return 0;
    }
    cout << "Precision factor (You can also use scientific notation like 1e-6 or so): " << flush;
    cin >> precision;
    if (precision <= 0)
    {
        cout << "Precision should be a positive real number\n";
        return 0;
    }

    double l = 0, r = max(1.0, num); // IMP: USE max(1.0, num) AS CASE IS DIFFERENT FOR num < 1.0
    while (r - l > precision)
    {
        double mid = l + (r - l) / 2;
        double temp = mid * mid;
        // We don't generally use temp == num as a termination condition as it is independent of precision factor thus resulting in inconsistencies in computing
        /*
        if (temp == num)
        {
            ans = mid;
            break;
        }
        */
        if (temp > num) r = mid;
        else l = mid;
    }

    cout << "Square root (printed till 10 digits after decimal point) = " << fixed << setprecision(10) << l + ((r - l) >> 2) << '\n';
    return 0;
}