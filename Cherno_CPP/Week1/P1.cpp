//Problem 1 — Digit Product & Sum Check

#include <iostream>

constexpr short BASE = 10;

int main()
{
    long long num = 1000; //Dummy input
    
    //Sum and product of digits
    int sum = 0;
    long long product = 1;
    for (int n = num, curr_digit; n != 0; n /= BASE)
    {
        curr_digit = n % BASE;
        sum += curr_digit;
        product *= curr_digit;
    }
    
    //Check condition
    if (!sum || !(product % sum))
        std::cout  << "YES" << std::endl;
    else
        std::cout << "NO" << std::endl;

    return 0;
}

/*
1. Learnt extracting current digit efficiently
2. pow(base, exponent), log(alpha), log10(beta)
*/
