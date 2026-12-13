#include <iostream>
#include "pricer/version.hpp"

int main()
{
    int x = 0;
    std::cout << "Hello, World!" << "\n";
    std::cout << "Version: " << pricer::version() << "\n";
    return 0;
}