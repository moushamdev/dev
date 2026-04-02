// Problem 3 — Manual Dynamic Array

// Preprocessor Directives
#include <algorithm>
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>

// Compile-time definitions
#define NUM_COMMANDS_MIN 1
#define NUM_COMMANDS_MAX 200000
#define OPERATION_COUNT 4
#define ARRAY_START_COUNT 1
#define DYNAMIC_ARR_SIZE_MULTIPLIER 2
#define DYN_ARR_ELT_LIM 1000000000000000000LL

// Compile-time constants
const std::string OPERATION_ARRAY[OPERATION_COUNT] = {"push", "pop", "size", "print"};

// Prototypes
bool stringCompare(std::string comparer, std::string comparand);
void push(long long *&arr, int &size, long long input, int &capacity);
void pop(long long arr[], int &size);
void print(long long arr[], int size);

int main()
{
    // Input variables
    int num_commands;
    long long *dyn_arr;
    int capacity = 1;
    try
    {
        dyn_arr = new long long[capacity];
    }
    catch (const std::bad_alloc &e)
    {
        std::cout << "Memory allocation failed: " << e.what() << std::endl;
        return 2; // Memory allocation failed
    }

    std::cout << "Number of commands: ";
    std::cin >> num_commands;
    std::cin.ignore();
    if (num_commands < NUM_COMMANDS_MIN || num_commands > NUM_COMMANDS_MAX)
    {
        std::cout << "Number of commmands out of constraint" << std::endl;
        ;
        return 1; // Number of commands out of constraint
    }

    int size = 0;
    for (int i = 0; i < num_commands; i++)
    {
        int operation = -1;
        std::string line;
        getline(std::cin, line);
        auto only_spaces = std::all_of(line.begin(), line.end(), [](char c)
                                       { return std::isspace(static_cast<unsigned char>(c)); });
        if (line.empty() || only_spaces)
        {
            std::cout << "Program ended as you pressed enter" << std::endl;
            return 0;
        }

        std::string command;
        long long value;

        std::stringstream ss(line);

        if (ss >> command) ;
        else 
        {
            std::cout << "No valid operation provided" << std::endl;
            i--;
            continue;
        }

        for (int j = 0; j < OPERATION_COUNT; j++)
        {
            if (stringCompare(OPERATION_ARRAY[j], command))
            {
                operation = j;
                break;
            }
        }

        switch (operation)
        {

        case 0: // Push
            if (ss >> value)
                ;
            else
            {
                std::cout << "Push statement requires argument to be pushed into the array" << std::endl;
                break;
            }

            if (value > DYN_ARR_ELT_LIM || value < -1 * DYN_ARR_ELT_LIM)
            {
                std::cout << "Sorry, the element given to push is not in constarint of max size of element of the array" << std::endl;
            }
            else
                push(dyn_arr, size, value, capacity);
            break;

        case 1: // Pop
            pop(dyn_arr, size);
            break;

        case 2: // Size
            std::cout << "Currently, the size of the array is " << size << std::endl;
            break;

        case 3: // Print
            print(dyn_arr, size);
            break;

        default:
            std::cout << "Sorry this operation ain't available, the only ones available are push, pop, size, print" << std::endl;
        }
    }

    delete[] dyn_arr;

    return 0;
}

bool stringCompare(std::string comparer, std::string comparand) // The one to be compared is called comparand and the one to be compared against is called comparer
{
    std::transform(comparand.begin(), comparand.end(), comparand.begin(), [](unsigned char c)
                   { return std::tolower(c); });

    return comparand == comparer;
}

void push(long long *&arr, int &size, long long input, int &capacity)
{
    if (size == capacity)
    {
        long long *temp;
        capacity *= DYNAMIC_ARR_SIZE_MULTIPLIER;
        try
        {
            temp = new long long[capacity];
        }
        catch (const std::bad_alloc &e)
        {
            std::cout << "Memory allocation failed: " << e.what() << std::endl;
            return; // Memory allocation failed
        }

        for (int i = 0; i < size; i++)
        {
            temp[i] = arr[i];
        }
        delete[] arr;
        arr = temp;
    }
    arr[size] = input;
    size++;
    return;
}

void pop(long long arr[], int &size)
{
    if (size > 0)
        size--;
    else
        std::cout << "No elements to pop!" << std::endl;
    return;
}

void print(long long arr[], int size)
{
    for (int i = 0; i < size; i++)
    {
        std::cout << arr[i];
        if (!(i == size - 1))
            std::cout << " " << std::endl;
    }
    std::cout << std::endl;
    return;
}

/*
EXIT STATUS:
0 - All good
1 - Number of commands out of constraint
2 - Memory allocation failed
*/
