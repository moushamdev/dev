
#include <bits/stdc++.h>

int main()
{
    std::string pass;
    int n;
    std::cin >> pass >> n;
    std::vector<std::string> words(n);
    for (int i = 0; i < n; i++)
        std::cin >> words[i];

    bool before = false;
    bool after = false;

    for (const auto& elt : words)
    {
        if (elt == pass)
        {
            std::cout << "YES" << std::endl;
            return 0;
        }

        if (elt[0] == pass[1])
            before = true;

        if (elt[1] == pass[0])
            after = true;

        if (before && after)
        {
            std::cout << "YES" << std::endl;
            return 0;
        }
    }

    std::cout << "NO" << std::endl;
    return 0;
}

/*
1. Use booleans for checking not always counter
*/
