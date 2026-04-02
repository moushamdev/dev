#include <bits/stdc++.h>
using namespace std;

constexpr int BASE = 10;
constexpr int MAX_SUM = 90;

int digit_sum(int num);

int main()
{
    int n;
    cin >> n;
    
    vector<int> nums;
    for (int i = n > MAX_SUM ? n - MAX_SUM : 0; i < n; i++)
        if (i + digit_sum(i) == n)
            nums.push_back(i);
            
    cout << nums.size() << '\n';
    for (const int& elt : nums)
        cout << elt << '\n';
        
    return 0;
}

int digit_sum(int num)
{
    int sum = 0;
    while (num)
    {
        sum += num % BASE;
        num /= BASE;
    }

    return sum;
}

/*
1. Let sum of digits be S(x)
   So, x + S(x) = n
       x = n - S(x) where S(x) <= 90 as there are max 10 digits in x as per constraints in the problem, and each digit can be atmost 9
       So, x >= n - 90 and ofc x < n
       So, we need to check 90 values

2. Make sure to handle negative number possibility carefully
*/
