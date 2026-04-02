#include <bits/stdc++.h>
using namespace std;

int main()
{
    long long a, b;
    cin >> a >> b;
    
    // Computing b! / a!
    long long last_digit = 1;
    for (long long i = a + 1; i <= b; i++)
    {
        if (last_digit == 0)
            break;
            
        last_digit = (last_digit * i) % 10;
    }
    
    cout << last_digit << '\n';
    return 0;
}
