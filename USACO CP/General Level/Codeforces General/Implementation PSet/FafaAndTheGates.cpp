// Make two variables last and curr to represent current and last kingdom

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    string s;
    cin >> n >> s;

    int x = 0, y = 0;
    int coins = 0;

    int last = 0; 
    // last = -1 → below (x > y)
    // last =  1 → above (y > x)
    // last =  0 → on diagonal / neutral

    for (char c : s) {
        if (c == 'U') y++;
        else x++;

        int cur;
        if (x > y) cur = -1;
        else if (y > x) cur = 1;
        else cur = 0;

        // Count only a direct kingdom-to-kingdom change
        if (cur != 0 && last != 0 && cur != last) {
            coins++;
        }

        if (cur != 0) last = cur;
    }

    cout << coins << '\n';
    return 0;
}


/*

// Count number of R and number of U and analyze changes in which has more number

#include <iostream>
#include <string>

int main()
{
    int len;
    std::string seq;
    std::cin >> len >> seq;
    
    int coins = 0;
    
    char start = seq[0];
    int count_prim = 0;
    int count_sec = 0;
    for (char &c : seq)
    {
        if (c == start)
            count_prim++;
        else
            count_sec++;
        
        if (count_sec > count_prim)
        {
            coins++;
            start = c;
            
            int temp = count_prim;
            count_prim = count_sec;
            count_sec = temp;
        }
    }

    std::cout << coins << std::endl;
    
    return 0;
}

/*

/*
1. Range based for loops, looping through characters of a string
2. Can take newline also as cin >> a >> b
3. <bits/stdc++.h>
4. Chained Comments
*/
