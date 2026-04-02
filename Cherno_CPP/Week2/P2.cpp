//Problem 2 — Reference Mutation Tracker

//Preprocessor directives
#include <cmath>
#include <iostream>

//Compile time constants
#define OPERATIVES 2
#define x_INDEX 0
#define delta_INDEX 1
#define LENGTH_MIN 1
#define LENGTH_MAX 200000
#define CONSTRAINT_NUM 1000000000000000000LL

//Prototypes
void mutate(long long& x, long long delta);

int main()
{
    //Input
    int length = 3;
    long long arr[length][OPERATIVES] = {{5, 3}, {0, 5}, {9, 2}}; //(x, delta) such that delta to be added to x
    
    //Constraint Check
    if (length < LENGTH_MIN || length > LENGTH_MAX)
    {
        std::cout << "Length of array not in constraint" << std::endl;
        return 1;
    }
    
    //Process
    for (int i = 0; i < length; i++)
    {
        //Check if array input in constraint
        if (abs(arr[i][x_INDEX]) > CONSTRAINT_NUM || abs(arr[i][delta_INDEX]) > CONSTRAINT_NUM)
        {
            std::cout << "Numbers in array are not in constraint" << std::endl;
            return 1;
        }
        
        mutate(arr[i][x_INDEX], arr[i][delta_INDEX]);
    }
    
    //Output
    std::cout << "The resultant numbers are:" << std::endl;
    for (int i = 0; i < length; i++)
    {
        std::cout << arr[i][x_INDEX] << std::endl;
    } 
    
    //Hold Program Terminal
    std::cin.get();
    return 0;
}

void mutate(long long& x, long long delta)
{
    x += delta;
    return;
}
