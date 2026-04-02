//Problem 4 — Collatz Steps

#include <iostream>

constexpr short EVEN_FACTOR = 2;

int main()
{
    //Dummy input
    long long N = 1000;
    
    //Count collatz steps
    int count = 0;
    while(N != 1)
    {
        if (N % EVEN_FACTOR == 0)
            N = N / 2;
        else
            N = 3 * N  + 1;
        count++;
    }
    
    std::cout << count << std::endl;
    return 0;
}

/*
Learnt and further need to learn counting approx number of steps in an algorithm
*/
