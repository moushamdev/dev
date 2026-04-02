// Problem 3 — Strange Calculator

#include <iostream>

constexpr short NUMBER_OF_OPERATIONS = 6;
constexpr char OPERATORS[NUMBER_OF_OPERATIONS] = {'+', '-', '*', '/', '%', '^'};

const long long UPPER_THRESHOLD = 1000000000000000000LL;
const long long LOWER_THRESHOLD = -1000000000000000000LL;

constexpr int EVEN_CONST = 2;

bool signs_different(long long a, long long b);

int main()
{
    // Dummy Inputs
    long long input1 = 21, input2 = 13;
    char operation = '^';

    // Operations
    long long result;
    switch (operation)
    {
    case OPERATORS[0]: // Addition
        if ((input2 >= 0 && input1 > UPPER_THRESHOLD - input2) || (input2 <= 0 && input1 <= LOWER_THRESHOLD - input2))
            goto OVERFLOW;
        result = input1 + input2;
        break;
    case OPERATORS[1]: // Subtration
        if ((input2 <= 0 && input1 > UPPER_THRESHOLD + input2) || (input2 >= 0 && input1 < LOWER_THRESHOLD + input2))
            goto OVERFLOW;
        result = input1 - input2;
        break;
    case OPERATORS[2]: // Multiplication
        if (input1 > 0)
        {
            if (input2 > 0 && input1 > UPPER_THRESHOLD / input2)
                goto OVERFLOW;
            if (input2 < 0 && input2 < LOWER_THRESHOLD / input1)
                goto OVERFLOW;
        }
        else if (input1 < 0)
        {
            if (input2 > 0 && input1 < LOWER_THRESHOLD / input2)
                goto OVERFLOW;
            if (input2 < 0 && input1 < UPPER_THRESHOLD / input2)
                goto OVERFLOW;
        }
        result = input1 * input2;
        break;
    case OPERATORS[3]: // Division
        if (input2)
        {
            result = input1 / input2;
            if (result < LOWER_THRESHOLD || result > UPPER_THRESHOLD)
                goto OVERFLOW;
        }
        else
            goto INVALID;
        break;
    case OPERATORS[4]: // Modulus
        if (input2)
        {
            result = input1 % input2;
            if ((result > UPPER_THRESHOLD) || (result < LOWER_THRESHOLD))
                goto OVERFLOW;
        }
        else
            goto INVALID;
        break;
    case OPERATORS[5]: // Exponentiation
        if (input2 < 0)
            goto INVALID;
        result = 1;
        if (input1 == 0)
        {
            result = 0;
            break;
        }
        else if (input1 == 1)
        {
            result = 1;
            break;
        }
        else if (input1 == -1)
        {
            result = (input2 % EVEN_CONST) ? -1 : 1;
        }
        for (int i = 0; i < input2; i++)
        {
            if (result > 0 && input1 > 0 && result > UPPER_THRESHOLD / input1)
                goto OVERFLOW;
            if (result > 0 && input1 < 0 && input1 < LOWER_THRESHOLD / result)
                goto OVERFLOW;
            if (result < 0 && input1 > 0 && result < LOWER_THRESHOLD / input1)
                goto OVERFLOW;
            if (result < 0 && input1 < 0 && result < UPPER_THRESHOLD / input1)
                goto OVERFLOW;

            result *= input1;
        }
        break;
    default:
        goto INVALID;
    }

    std::cout << result << std::endl;
    return 0; // Proper Result

INVALID:
    std::cout << "INVALID" << std::endl;
    return 2; // Invalid

OVERFLOW:
    std::cout << "OVERFLOW" << std::endl;
    return 1; // Overflow
}

bool signs_different(long long a, long long b)
{
    return ((a < 0) != (b < 0)) ? true : false;
}

/*
Learnt Addressing edge cases properly
*/
