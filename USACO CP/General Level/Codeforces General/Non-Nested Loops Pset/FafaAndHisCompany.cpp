#include <bits/stdc++.h>
using namespace std;
 
int main() {
    int n;
    cin >> n;
 
    int divisors = 0;
    for (int i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            divisors++;
            if (i * i != n)
                divisors++;
        }
    }
 
    // exclude l = n
    cout << divisors - 1 << '\n';
    return 0;
}

/*
1. In loops, conditions doesn't necessarily mean i < something, it can also be i operator i < something or any condition basically so no use of sqrt here
2. Addition is approximately 1 CPU cycle and multiplication is approximately 3 CPU cycles whereas division is 20-30 CPU cycles
*/

#ifdef false

#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n;
    cin >> n;
    int count = 1;
    int root = round(sqrt(n));
    for (int i = 2; i <= root; i++)
    {
        if (n % i)
            continue;
        count += 2;
    }
    if (root * root == n)
        count--;
        
    cout << count << "\n";
    return 0;
}

#endif

/*
1. Use round not truncate for checking perfect square as sqrt can be having floating point imprecision
2. Use long long for safety as often don't wanna handle precision now and then
*/
