#include <iostream>
#include <cstring>

int main()
{
    char *buffer = new int[8];
    memset(buffer, 0, 8);
    for (int i = 0; i < 8; i++)
    {
        std::cout << *(buffer + i) << std::endl;
    }
    delete[] buffer;
    std::cin.get();
}
