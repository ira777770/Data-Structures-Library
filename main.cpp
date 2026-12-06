#include <iostream>

#include "zlasdtest/test.hpp"
#include "zmytest/test.hpp"

/* ************************************************************************** */

int main() {

    std::cout << "=========================================\n";
    std::cout << "        LASD Libraries - 2025           \n";
    std::cout << "=========================================\n\n";


    lasdtest();

    std::cout << "\n\n";
    std::cout << "=========================================\n";
    std::cout << "        My Test - Libraries - 2025       \n";
    std::cout << "=========================================\n\n";


    mytest::mytest();

    std::cout << "\n\nAll tests completed.\n";

    return 0;
}