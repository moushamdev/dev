#include <iostream>

void result(unsigned int &s, unsigned int &v1, unsigned int &v2, unsigned int &t1, unsigned int &t2)
{
    unsigned long long time1 = v1 * s + 2 * t1;
    unsigned long long time2 = v2 * s + 2 * t2;

    if (time1 < time2)
        std::cout << "First" << std::endl;
    else if (time1 > time2)
        std::cout << "Second" << std::endl;
    else
        std::cout << "Friendship" << std::endl;

    return;
}

int main()
{
    unsigned int s;
    unsigned int v1;
    unsigned int v2;
    unsigned int t1;
    unsigned int t2;
    std::cin >> s >> v1 >> v2 >> t1 >> t2;
    result(s, v1, v2, t1, t2);

    return 0;
}

/*
1. For multiple input variables, we can have cin << a << b << ..... and so on to get whitespace (' ', '\n', \t') separated values
2. For single fixed character separated values use, cin >> a >> comma >> b >> comma >> c; (where char comma; is declared previously)
3. For string in between either use getline or for loop
*/
