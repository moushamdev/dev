//Problem 1 — Pointer Swap Analyzer

//Preprocessor directives
#include <iostream>

//Prototypes
void pswap(long long *a, long long *b);

int main()
{
    //Input
    long long num1 = 1000;
    long long num2 = 2000;
    std::cout << "The input numbers are: " << num1 << ", " << num2 << std::endl;

    //Process
    pswap(&num1, &num2);

    //Output
    std::cout << "The output numbers are: " << num1 << ", " << num2 << std::endl;

    //Hold program terminal
    std::cin.get();
    return 0;
}

void pswap(long long *a, long long *b)
{
    *a = *a ^ *b;
    *b = *a ^ *b;
    *a = *a ^ *b;
    return;
}
