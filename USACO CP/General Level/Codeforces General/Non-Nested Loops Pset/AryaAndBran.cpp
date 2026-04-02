#include <bits/stdc++.h>

constexpr int MAX_PER_DAY = 8;
constexpr int UNAVAILABLE = -1;

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n; // n days
    int k; // k candies to be given
    std::cin >> n >> k;

    std::vector<int> arr(n);
    for (int &elt : arr)
    {
        std::cin >> elt;
    }

    int sum = 0;
    int available = 0;
    for (std::size_t i = 0; i < arr.size(); i++)
    {
        int elt = arr[i];
        available += elt;
        if (available > MAX_PER_DAY)
        {
            sum += MAX_PER_DAY;
            available -= MAX_PER_DAY;
        }
        else
        {
            sum += available;
            available = 0;
        }

        if (sum >= k)
        {
            std::cout << i + 1 << "\n";
            return 0;
        }
    }

    std::cout << UNAVAILABLE << "\n";
    return 0;
}

/*
1. Declaring inside loop
2. std::size_t i (Make sure to use std:: namespace)
3. Signed/Unsigned issue may appear for std::size_t and signed datatypes (Maintain consistent datatype to compare instead of casting)
4. Use MAX_SOMETHING or something like that so that std::max not shadowed
5. Read Question carefully why each and every statement is written
*/
