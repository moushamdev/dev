//Problem 5 — Balanced Numbers in a Range

#include <cmath>
#include <iostream>

//Compile time constant expressions
constexpr short EVEN_HALF = 2;
constexpr short BASE = 10;
constexpr short MAX_DIGIT = 9;

//Prototypes
int sum_digits(int num);

int main()
{
    //Dummy inputs (Note that L and R are integers in [1, 10^12])
    long long L = 1000, R = 2000;
    int digits_L = log10(L) + 1, digits_R = log10(R) + 1;
    
    long long count = 0;

    //Calculate number of nos. for intermediate number of digits
    for (int intermediate_digit = digits_L + 1, int half; intermediate_digit < digits_R; intermediate_digit++)
    {
        half = intermediate_digit / 2;
        for (int target_sum = 1; target_sum <= MAX_DIGIT * half; target_sum++)
        {
            int combi_count = 0;
            /*
            For x1 + x2 + .... + xr = n and all xi < k
            We have number of solutions equals,
            summation from i = 0 to floor(n/k) of ((-1)^(i) * (r choose i) * (n - ik + r - 1 choose r - 1))
            */
            for (int i = 0; i <= target_sum / MAX_DIGIT; i++)
            {
                if (i % EVEN_HALF)
                    combi_count += -(combinations(half, i) * combinations(target_sum - i * MAX_DIGIT + half - 1, half - 1));
                else
                    combi_count += combinations(half, i) * combinations(target_sum - i * MAX_DIGIT + half - 1, half - 1);
            }
            
            if (intermediate_digit % EVEN_HALF)
                count += combi_count * combi_count * BASE; //Each half with combi_count ways and the middle digit with 10 ways
            else
                count += combi_count * combi_count; //Each half with combi_count ways
        }
    }

    
    
    std::cout << count << std::endl;
    return 0;
}

int sum_digits(int num)
{
    int sum = 0;
    for (int n = num, curr_digit; n != 0; n /= BASE)
    {
        curr_digit = n % BASE;
        sum += curr_digit;
    }
    
    return sum;
}

int combinations(int n, int r)
{
    if (n < r) return 0; //We can't choose more than n objects from n objects
    int numerator = 1, denominator = std::tgamma(n - r + 1); //For positive integers n, tgamma(n) = (n-1)!
    for (int i = n; i > r; i--)
    {
        numerator *= i;
    }
    return numerator / denominator;
}

/*
1. Addressing problem using combinatorics and dynamic programming
2. 10^6 iterations we can trust PC on easily more than that tryna find efficient algorithm
3. tgamma use for factorial
*/
